#pragma once

#include "detail.h"
#include "type/bitmask.h"

namespace simd {

[[nodiscard]]
int32_t strcmp(const char* x1, const char* x2) noexcept;

[[nodiscard]]
int32_t strncmp(const char* x1, const char* x2, size_t len) noexcept;

[[nodiscard]]
int32_t strcasecmp(const char* x1, const char* x2) noexcept;

[[nodiscard]]
int32_t strncasecmp(const char* x1, const char* x2, size_t len) noexcept;

[[nodiscard]]
int32_t memcmp(const void* x1, const void* x2, size_t size) noexcept;

namespace detail::compare {

template <typename SimdT>
requires SimdBackendLike<SimdT>
[[nodiscard]]
SimdT::mask_t str_mask(
        const typename SimdT::reg_t vx1,
        const typename SimdT::reg_t vx2
) noexcept;

template <typename SimdT>
requires SimdBackendLike<SimdT>
[[nodiscard]]
SimdT::mask_t str_case_mask(
        const typename SimdT::reg_t vx1,
        const typename SimdT::reg_t vx2
) noexcept;

template <typename SimdT>
requires SimdBackendLike<SimdT>
[[nodiscard]]
SimdT::mask_t mem_mask(
        const typename SimdT::reg_t vx1,
        const typename SimdT::reg_t vx2
) noexcept;

template <OperationType CompareType, bool IgnoreSize>
[[nodiscard]]
int32_t compare(
        const unsigned char* x1, const unsigned char* x2,
        [[maybe_unused]] size_t size = 0
) noexcept;

template <size_t Bits, OperationType CompareType>
requires SimdBackendLike<SimdBackend<Bits>>
[[nodiscard]]
bool compare_blocks(
        const unsigned char*& x1, const unsigned char*& x2,
        size_t& room, int32_t& result
) noexcept;

} // namespace detail::compare

/********************/
/** Initializations */
/********************/

inline int32_t strcmp(const char* const x1, const char* const x2) noexcept {
    return detail::compare::compare<detail::OperationType::STR, true>(
        (const unsigned char*)x1, (const unsigned char*)x2
    );
}

inline int32_t strncmp(
    const char* const x1, const char* const x2,
    const size_t len
) noexcept {
    return detail::compare::compare<detail::OperationType::STR, false>(
        (const unsigned char*)x1, (const unsigned char*)x2, len
    );
}

inline int32_t strcasecmp(
    const char* const x1, const char* const x2
) noexcept {
    return detail::compare::compare<detail::OperationType::STRCASE, true>(
        (const unsigned char*)x1, (const unsigned char*)x2
    );
}

inline int32_t strncasecmp(
    const char* const x1, const char* const x2,
    const size_t len
) noexcept {
    return detail::compare::compare<detail::OperationType::STRCASE, false>(
        (const unsigned char*)x1, (const unsigned char*)x2, len
    );
}

inline int32_t memcmp(
    const void* const x1, const void* const x2, const size_t size
) noexcept {
    return detail::compare::compare<detail::OperationType::MEM, false>(
        (const unsigned char*)x1, (const unsigned char*)x2, size
    );
}

namespace detail::compare {

template <typename SimdT>
requires detail::SimdBackendLike<SimdT>
inline SimdT::mask_t str_mask(
    const typename SimdT::reg_t vx1,
    const typename SimdT::reg_t vx2
) noexcept {
    /* Get the simd wrapper */
    using simd_t = SimdT;
    using reg_t  = simd_t::reg_t;

    /* Compare two sides */
    const reg_t equal = simd_t::cmpeq_epi8(vx1, vx2);

    /* Compare for a null-terminator */
    const reg_t is_zero = simd_t::cmpeq_epi8(vx1, simd_t::setzero());

    /* Merge the equal and is_zero regs and get the common mask */
    return simd_t::movemask_epi8(simd_t::andnot(is_zero, equal));
}

template <typename SimdT>
requires detail::SimdBackendLike<SimdT>
inline SimdT::mask_t str_case_mask(
    const typename SimdT::reg_t vx1,
    const typename SimdT::reg_t vx2
) noexcept {
    /* Get the simd wrapper */
    using simd_t = SimdT;
    using reg_t = simd_t::reg_t;

    /* Compare two sides in the common case */
    const reg_t equal =
        simd_t::cmpeq_epi8(lower_reg<simd_t>(vx1), lower_reg<simd_t>(vx2));

    /* Compare for a null-terminator (lowering doesn't touch the zero) */
    const reg_t is_zero = simd_t::cmpeq_epi8(vx1, simd_t::setzero());

    /* Merge the equal and is_zero regs and get the common mask */
    return simd_t::movemask_epi8(simd_t::andnot(is_zero, equal));
}

template <typename SimdT>
requires detail::SimdBackendLike<SimdT>
inline SimdT::mask_t mem_mask(
    const typename SimdT::reg_t vx1,
    const typename SimdT::reg_t vx2
) noexcept {
    /* Get the simd wrapper */
    using simd_t = SimdT;
    using reg_t = simd_t::reg_t;

    /* Compare two sides */
    const reg_t equal = simd_t::cmpeq_epi8(vx1, vx2);

    /* Return the 'equal' mask */
    return simd_t::movemask_epi8(equal);
}

template <detail::OperationType CompareType, bool IgnoreSize>
inline int32_t compare(
    const unsigned char* x1, const unsigned char* x2,
    [[maybe_unused]] size_t size
) noexcept {
    static_assert(CompareType != OperationType::MEM || !IgnoreSize,
                  "memcmp needs the size");

    /* Check for the equal pointers */
    if (x1 == x2) return 0;

    /* Try to use the SIMD */
    for (;;) {
        /* Check for the zero size */
        if constexpr (!IgnoreSize)
            if (size == 0) return 0;

        /* How many bytes we can safely process in this iteration */
        size_t room;
        if constexpr (CompareType == OperationType::MEM)
            room = size;
        else if constexpr (IgnoreSize)
            room = page_room(x1, x2);
        else
            room = min(page_room(x1, x2), size);
        const size_t total = room;

        [[maybe_unused]] int32_t result;
#ifdef SUPPORT_AVX2
        if (compare_blocks<256, CompareType>(x1, x2, room, result))
            return result;
#endif
#ifdef SUPPORT_SSE2
        if (compare_blocks<128, CompareType>(x1, x2, room, result))
            return result;
#endif
        /* Scalar tail: the rest of the room (less than one register) */
        for (; room > 0; --room, ++x1, ++x2) {
            /* If we found the difference */
            if (*x1 != *x2) {
                /* For ignore case compare */
                if constexpr (CompareType == OperationType::STRCASE) {
                    /* Check for a swapped case of ascii alphabet */
                    if (const unsigned char c1 = to_lower_ascii(*x1),
                                            c2 = to_lower_ascii(*x2);
                        c1 != c2
                    ) return (int32_t)c1 - (int32_t)c2;
                }

                /* For regular compare */
                else return (int32_t)*x1 - (int32_t)*x2;
            }

            /* Check for the null-terminator */
            if constexpr (CompareType != OperationType::MEM)
                if (*x1 == '\0') return 0;
        }

        /* We have consumed exactly total bytes */
        if constexpr (!IgnoreSize) size -= total;
    }
}

template <size_t Bits, detail::OperationType CompareType>
requires detail::SimdBackendLike<detail::SimdBackend<Bits>>
inline bool compare_blocks(
    const unsigned char*& x1, const unsigned char*& x2,
    size_t& room, int32_t& result
) noexcept {
    /* Get the simd wrapper */
    using simd_t = SimdBackend<Bits>;
    using reg_t = simd_t::reg_t;
    using mask_t = simd_t::mask_t;

    /* Less than one register: nothing to do (and nothing to step back into) */
    if (room < sizeof(reg_t)) return false;

    /* Compare one register. Returns true if we found the difference
       or the null-terminator (the result is saved in this case) */
    const auto compare = [&result](
        const unsigned char* ptr1,
        const unsigned char* ptr2
    ) noexcept -> bool {
        /* Load the data to the reg */
        reg_t vx1, vx2;
        if constexpr (CompareType == OperationType::MEM) {
            vx1 = simd_t::loadu(ptr1);
            vx2 = simd_t::loadu(ptr2);
        } else {
            vx1 = simd_t::loadu_string(ptr1);
            vx2 = simd_t::loadu_string(ptr2);
        }

        /* Save the equal mask here */
        Bitmask<mask_t> mask;
        if constexpr (CompareType == OperationType::STR)
            mask = str_mask<simd_t>(vx1, vx2);
        else if constexpr (CompareType == OperationType::STRCASE)
            mask = str_case_mask<simd_t>(vx1, vx2);
        else
            mask = mem_mask<simd_t>(vx1, vx2);

        /* All chars are equal and there is no null-terminator */
        if (mask.All()) return false;

        /* Save the difference */
        const size_t index = mask.CountOnesRight();
        if constexpr (CompareType == OperationType::STRCASE)
            result = (int32_t)to_lower_ascii(ptr1[index]) -
                     (int32_t)to_lower_ascii(ptr2[index]);
        else
            result = (int32_t)ptr1[index] -
                     (int32_t)ptr2[index];
        return true;
    };

    /* Main loop: whole registers (the same as it was before) */
    do {
        if (compare(x1, x2)) return true;
        room -= (size_t)sizeof(reg_t);
        x1   += sizeof(reg_t);
        x2   += sizeof(reg_t);
    } while (room >= sizeof(reg_t));

    /* Tail: one overlapping step back,
     * So the load ends exactly at the end of the room.
     * The overlap is already checked:
     * It is equal and has no null-terminator */
    if (room > 0) {
        const size_t back = sizeof(reg_t) - room;
        if (compare(x1 - back, x2 - back)) return true;
        x1  += room;
        x2  += room;
        room = 0;
    }

    /* The whole room is consumed and nothing was found */
    return false;
}

} // namespace detail::compare

} // namespace simd
