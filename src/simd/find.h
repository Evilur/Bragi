#pragma once

#include "simd/detail.h"
#include "type/bitmask.h"

namespace simd {

[[nodiscard]]
size_t strlen(const char* str) noexcept;

[[nodiscard]]
size_t strnlen(const char* str, uint32_t size) noexcept;

[[nodiscard]]
const char* strchr(const char* str, char c) noexcept;

[[nodiscard]]
char* strchr(char* str, char c) noexcept;

[[nodiscard]]
const char* strnchr(const char* str, size_t size, char c) noexcept;

[[nodiscard]]
char* strnchr(char* str, size_t size, char c) noexcept;

[[nodiscard]]
const void* memchr(const void* ptr, char c, size_t size) noexcept;

[[nodiscard]]
void* memchr(void* ptr, char c, size_t size) noexcept;

namespace detail::find {

template <typename SimdT>
requires SimdBackendLike<SimdT>
[[nodiscard]]
SimdT::mask_t str_chr_mask(
    const typename SimdT::reg_t vs,
    const typename SimdT::reg_t vc
) noexcept;

template <typename SimdT>
requires SimdBackendLike<SimdT>
[[nodiscard]]
SimdT::mask_t mem_chr_mask(
    const typename SimdT::reg_t vs,
    const typename SimdT::reg_t vc
) noexcept;

template <OperationType FindType, bool IgnoreSize>
[[nodiscard]]
const unsigned char* find_chr(
    const unsigned char* ptr, unsigned char c,
    [[maybe_unused]] size_t size = 0
) noexcept;

template <size_t Bits, OperationType FindType>
requires SimdBackendLike<SimdBackend<Bits>>
[[nodiscard]]
bool find_chr_in_block(
    const unsigned char*& ptr, size_t& room,
    unsigned char c, const unsigned char*& result
) noexcept;

} // namespace detail::find

/********************/
/** Initializations */
/********************/

inline size_t strlen(const char* const str) noexcept {
    /* The null-terminator is the needle, so find_chr never returns nullptr */
    return (size_t)(
        detail::find::find_chr<detail::OperationType::STR, true>(
            (const unsigned char*)str, '\0'
        ) - (const unsigned char*)str
    );
}

inline size_t strnlen(const char* const str, const uint32_t size) noexcept {
    /* Try to get the string end */
    const unsigned char* const end =
        detail::find::find_chr<detail::OperationType::STR, false>(
            (const unsigned char*)str, '\0', size
        );

    /* nullptr: there is no null-terminator within the first 'size' bytes */
    return end ? (size_t)(end - (const unsigned char*)str) : size;
}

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

inline const char* strnchr(
    const char* const str, const size_t size, const char c
) noexcept {
    return (const char*)
    detail::find::find_chr<detail::OperationType::STR, false>(
        (const unsigned char*)str, (unsigned char)c, size
    );
}

inline char* strnchr(
    char* const str, const size_t size, const char c
) noexcept {
    return (char*)
    detail::find::find_chr<detail::OperationType::STR, false>(
        (unsigned char*)str, (unsigned char)c, size
    );
}

inline const void* memchr(
    const void* const str, const char c, const size_t size
) noexcept {
    return (const void*)
    detail::find::find_chr<detail::OperationType::MEM, false>(
        (const unsigned char*)str, (unsigned char)c, size
    );
}

inline void* memchr(
    void* const str, const char c, const size_t size
) noexcept {
    return (void*)
    detail::find::find_chr<detail::OperationType::MEM, false>(
        (unsigned char*)str, (unsigned char)c, size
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

template <typename SimdT>
requires detail::SimdBackendLike<SimdT>
inline SimdT::mask_t mem_chr_mask(
    const typename SimdT::reg_t vs,
    const typename SimdT::reg_t vc
) noexcept {
    /* Get the simd wrapper */
    using simd_t = SimdT;
    using reg_t  = simd_t::reg_t;
    using mask_t = simd_t::mask_t;

    /* Compare with the needle */
    const reg_t is_chr = simd_t::cmpeq_epi8(vs, vc);

    /* Get the mask */
    return (mask_t)simd_t::movemask_epi8(is_chr);
}

template <OperationType FindType, bool IgnoreSize>
inline const unsigned char* find_chr(
    const unsigned char* ptr, const unsigned char c,
    [[maybe_unused]] size_t size
) noexcept {
    static_assert(FindType != OperationType::STRCASE, "Invalid FindType");
    static_assert(FindType != OperationType::MEM || !IgnoreSize,
                  "memchr needs the size");

    /* Try to use the SIMD */
    for (;;) {
        /* Check for the zero size */
        if constexpr (!IgnoreSize)
            if (size == 0) return nullptr;

        /* How many bytes we can safely process in this iteration */
        size_t room;
        if constexpr (FindType == OperationType::MEM)
            room = size;
        else if constexpr (IgnoreSize)
            room = page_room(ptr);
        else
            room = min(page_room(ptr), size);
        const size_t total = room;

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
            if (FindType == OperationType::STR)
                if (*ptr == '\0') return nullptr;
        }

        /* We have consumed exactly total bytes */
        if constexpr (!IgnoreSize) size -= total;
    }
}

template <size_t Bits, OperationType FindType>
requires detail::SimdBackendLike<detail::SimdBackend<Bits>>
inline bool find_chr_in_block(
    const unsigned char*& ptr, size_t& room,
    const unsigned char c, const unsigned char*& result
) noexcept {
    static_assert(FindType != OperationType::STRCASE, "Invalid FindType");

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
#   pragma GCC diagnostic push
#   pragma GCC diagnostic ignored "-Wunused-lambda-capture"
    const auto check = [&result, vc, c](
        const unsigned char* ptr
    ) noexcept -> bool {
#   pragma GCC diagnostic pop
        /* Save the mask here */
        Bitmask<mask_t> mask;
        if constexpr (FindType != OperationType::MEM)
            mask = str_chr_mask<simd_t>(simd_t::loadu_string(ptr), vc);
        else
            mask = mem_chr_mask<simd_t>(simd_t::loadu(ptr), vc);

        /* There is neither the needle or the null-terminator */
        if (mask.None()) return false;

        /* The stop byte is the needle or the null-terminator.
           In the second case the needle is not in the string */
        const unsigned char* const stop = ptr + mask.CountZeroesRight();
        if constexpr (FindType != OperationType::MEM)
            result = *stop == c ? stop : nullptr;
        else
            result = stop;
        return true;
    };

    /* Main loop: whole registers */
    do {
        if (check(ptr)) return true;
        room -= (size_t)sizeof(reg_t);
        ptr  += sizeof(reg_t);
    } while (room >= sizeof(reg_t));

    /* Tail: one overlapping step back,
     * So the load ends exactly at the end of the room.
     * The overlap is already checked:
     * It has neither the needle nor the null-terminator */
    if (room > 0) {
        const size_t back = sizeof(reg_t) - room;
        if (check(ptr - back)) return true;
        ptr  += room;
        room = 0;
    }

    /* The whole room is consumed and nothing was found */
    return false;
}

} // namespace detail::find

} // namespace simd
