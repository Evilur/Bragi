#pragma once

#include "simd/detail.h"
#include "type/bitmask.h"

namespace simd {

[[nodiscard]]
const char* strchr(const char* str, char c) noexcept;

[[nodiscard]]
char* strchr(char* str, char c) noexcept;

namespace detail::find {

template <typename SimdT>
requires SimdBackendLike<SimdT>
[[nodiscard]]
SimdT::mask_t str_chr_mask(
    const typename SimdT::reg_t vs,
    const typename SimdT::reg_t vc
) noexcept;

template <OperationType FindType, bool IgnoreSize>
[[nodiscard]]
const unsigned char* find_chr(
    const unsigned char* ptr, unsigned char c, uint32_t size = 0
) noexcept;

template <uint32_t Bits, OperationType FindType>
requires SimdBackendLike<SimdBackend<Bits>>
[[nodiscard]]
bool find_chr_in_block(
    const unsigned char*& ptr, uint32_t& room,
    unsigned char c, const unsigned char*& result
) noexcept;

} // namespace detail::find

/********************/
/** Initializations */
/********************/

inline const char* strchr(const char* const str, const char c) noexcept {
    return (const char*)
    detail::find::find_chr<detail::OperationType::STR, true>(
        (const unsigned char*)str, (unsigned char)c
    );
}

inline char* strchr(char* const str, const char c) noexcept {
    return (char*)
    detail::find::find_chr<detail::OperationType::STR, true>(
        (unsigned char*)str, (unsigned char)c
    );
}

namespace detail::find {

template <typename SimdT>
requires detail::SimdBackendLike<SimdT>
inline SimdT::mask_t str_chr_mask(
    const typename SimdT::reg_t vs,
    const typename SimdT::reg_t vc
) noexcept {
    /* Get the simd wrapper */
    using simd_t = SimdT;
    using reg_t  = simd_t::reg_t;
    using mask_t = simd_t::mask_t;

    /* Compare with the needle */
    const reg_t is_chr = simd_t::cmpeq_epi8(vs, vc);

    /* Compare for a null-terminator */
    const reg_t is_zero = simd_t::cmpeq_epi8(vs, simd_t::setzero());

    /* Merge the is_chr and is_zero regs and get the common mask */
    return (mask_t)simd_t::movemask_epi8(simd_t::or_si(is_chr, is_zero));
}

template <OperationType FindType, bool IgnoreSize>
inline const unsigned char* find_chr(
    const unsigned char* ptr, const unsigned char c, const uint32_t size
) noexcept {
    /* Try to use the SIMD */
    for (;;) {
        /* How many bytes we can safely process in this iteration */
        uint32_t room = page_room(ptr);

        [[maybe_unused]] const unsigned char* result;
#ifdef SUPPORT_AVX2
        if (find_chr_in_block<256, FindType>(ptr, room, c, result))
            return result;
#endif
#ifdef SUPPORT_SSE2
        if (find_chr_in_block<128, FindType>(ptr, room, c, result))
            return result;
#endif
        /* Scalar tail: the rest of the room (less than one register) */
        for (; room > 0; --room, ++ptr) {
            /* The needle (it can be the null-terminator as well) */
            if (*ptr == c) return ptr;

            /* The null-terminator: there is no needle in the string */
            if (*ptr == '\0') return nullptr;
        }
    }
}

template <uint32_t Bits, OperationType FindType>
requires detail::SimdBackendLike<detail::SimdBackend<Bits>>
inline bool find_chr_in_block(
    const unsigned char*& ptr, uint32_t& room,
    const unsigned char c, const unsigned char*& result
) noexcept {
    /* Get the simd wrapper */
    using simd_t = SimdBackend<Bits>;
    using reg_t = simd_t::reg_t;
    using mask_t = simd_t::mask_t;

    /* Less than one register: nothing to do (and nothing to step back into) */
    if (room < sizeof(reg_t)) return false;

    /* Fill the whole register with the needle */
    const reg_t vc = simd_t::set1_epi8((char)c);

    /* Check one register. Returns true if we found the needle
       or the null-terminator (the result is saved in this case) */
    const auto check = [&result, vc, c](
        const unsigned char* ptr
    ) noexcept -> bool {
        /* Save the mask here */
        Bitmask<mask_t> mask;
        mask = str_chr_mask<simd_t>(simd_t::loadu_string(ptr), vc);

        /* There is neither the needle or the null-terminator */
        if (mask.All()) return false;

        /* The stop byte is the needle or the null-terminator.
           In the second case the needle is not in the string */
        const unsigned char* const stop = ptr + mask.CountZeroesRight();
        result = *stop == c ? stop : nullptr;
        return true;
    };

    /* Main loop: whole registers */
    do {
        if (check(ptr)) return true;
        room -= (uint32_t)sizeof(reg_t);
        ptr  += sizeof(reg_t);
    } while (room >= sizeof(reg_t));

    /* Tail: one overlapping step back,
     * So the load ends exactly at the end of the room.
     * The overlap is already checked:
     * It has neither the needle nor the null-terminator */
    if (room > 0) {
        const uint32_t back = sizeof(reg_t) - room;
        if (check(ptr - back)) return true;
        ptr  += room;
        room = 0;
    }

    /* The whole room is consumed and nothing was found */
    return false;
}

} // namespace detail::find

} // namespace simd
