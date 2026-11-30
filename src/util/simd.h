#pragma once

#include "type/bitmask.h"
#include "util/arch_traits.h"
#include "util/concept_traits.h"
#include "util/minmax.h"

#include <cstdint>
#include <immintrin.h>
#include <unistd.h>
#include <type_traits>

/**
 * A namespace implementing some fast, SIMD-using functions
 * @author Evilur <the.evilur@gmail.com>
 */
namespace simd {

[[nodiscard]]
int32_t strcmp(const char* x1, const char* x2) noexcept;

[[nodiscard]]
int32_t strcmp(const char* x1, const char* x2, uint32_t len) noexcept;

[[nodiscard]]
int32_t strcasecmp(const char* x1, const char* x2) noexcept;

[[nodiscard]]
int32_t strcasecmp(const char* x1, const char* x2, uint32_t len) noexcept;

[[nodiscard]]
int32_t memcmp(const void* x1, const void* x2, uint32_t size) noexcept;

namespace detail {

template <uint32_t Bits>
struct SimdBackend;

template <typename T>
concept SimdBackendLike = requires(
    const void* ptr,
    typename T::reg_t reg,
    char c
) {
    typename T::reg_t;
    typename T::mask_t;
    { T::loadu(ptr) }           -> returns<typename T::reg_t>;
    { T::loadu_string(ptr) }    -> returns<typename T::reg_t>;
    { T::setzero() }            -> returns<typename T::reg_t>;
    { T::cmpeq_epi8(reg, reg) } -> returns<typename T::reg_t>;
    { T::andnot(reg, reg) }     -> returns<typename T::reg_t>;
    { T::movemask_epi8(reg) }   -> returns<typename T::mask_t>;
    { T::set1_epi8(c) }         -> returns<typename T::reg_t>;
    { T::add_epi8(reg, reg) }   -> returns<typename T::reg_t>;
    { T::cmpgt_epi8(reg, reg) } -> returns<typename T::reg_t>;
    { T::and_si(reg, reg) }     -> returns<typename T::reg_t>;
    { T::or_si(reg, reg) }      -> returns<typename T::reg_t>;
};

#ifdef ARCH_X86
#define SIMD_DEFINE_BACKEND(BITS, PFX)                                        \
template <>                                                                   \
struct SimdBackend<BITS> final {                                              \
    PREVENT_INSTANTIATION(SimdBackend);                                       \
                                                                              \
    using reg_t  = __m##BITS##i;                                              \
    using mask_t = std::conditional_t<BITS == 128, uint16_t,                  \
                   std::conditional_t<BITS == 256, uint32_t,                  \
                   std::conditional_t<BITS == 512, uint64_t,                  \
                   uint8_t>>>;                                                \
    static_assert(!std::is_same_v<mask_t, uint8_t>, "Invalid SIMD backend");  \
                                                                              \
    [[nodiscard]]                                                             \
    static inline reg_t loadu(const void* p) noexcept                         \
    { return PFX##_loadu_si##BITS((const reg_t*)(p)); }                       \
                                                                              \
    [[nodiscard]]                                                             \
    __attribute__((no_sanitize_address))                                      \
    static inline reg_t loadu_string(const void* p) noexcept                  \
    { return PFX##_loadu_si##BITS((const reg_t*)(p)); }                       \
                                                                              \
    [[nodiscard]]                                                             \
    static inline reg_t setzero() noexcept                                    \
    { return PFX##_setzero_si##BITS(); }                                      \
                                                                              \
    [[nodiscard]]                                                             \
    static inline reg_t cmpeq_epi8(reg_t a, reg_t b) noexcept                 \
    { return PFX##_cmpeq_epi8(a, b); }                                        \
                                                                              \
    [[nodiscard]]                                                             \
    static inline reg_t andnot(reg_t a, reg_t b) noexcept                     \
    { return PFX##_andnot_si##BITS(a, b); }                                   \
                                                                              \
    [[nodiscard]]                                                             \
    static inline reg_t set1_epi8(char c) noexcept                            \
    { return PFX##_set1_epi8(c); }                                            \
                                                                              \
    [[nodiscard]]                                                             \
    static inline reg_t add_epi8(reg_t a, reg_t b) noexcept                   \
    { return PFX##_add_epi8(a, b); }                                          \
                                                                              \
    [[nodiscard]]                                                             \
    static inline reg_t cmpgt_epi8(reg_t a, reg_t b) noexcept                 \
    { return PFX##_cmpgt_epi8(a, b); }                                        \
                                                                              \
    [[nodiscard]]                                                             \
    static inline reg_t and_si(reg_t a, reg_t b) noexcept                     \
    { return PFX##_and_si##BITS(a, b); }                                      \
                                                                              \
    [[nodiscard]]                                                             \
    static inline reg_t or_si(reg_t a, reg_t b) noexcept                      \
    { return PFX##_or_si##BITS(a, b); }                                       \
                                                                              \
    [[nodiscard]]                                                             \
    static inline mask_t movemask_epi8(reg_t v) noexcept                      \
    { return (mask_t)PFX##_movemask_epi8(v); }                                \
};

#ifdef SUPPORT_SSE2
SIMD_DEFINE_BACKEND(128, _mm)
#endif

#ifdef SUPPORT_AVX2
SIMD_DEFINE_BACKEND(256, _mm256)
#endif

#undef SIMD_DEFINE_BACKEND
#endif // ARCH_X86

inline constexpr uint64_t K_PAGE_SIZE = 4096;
inline constexpr uint64_t K_PAGE_MASK = K_PAGE_SIZE - 1;

enum class OperationType : uint8_t { STR, STRCASE, MEM };

[[nodiscard]]
uint32_t page_room(const void* ptr) noexcept;

[[nodiscard]]
uint32_t page_room(
    const void* ptr1, const void* ptr2
) noexcept;

unsigned char to_lower_ascii(unsigned char c) noexcept;

template <typename SimdT>
requires SimdBackendLike<SimdT>
[[nodiscard]]
SimdT::reg_t lower_reg(const typename SimdT::reg_t v) noexcept;

namespace compare {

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
    uint32_t size = 0
) noexcept;

template <uint32_t Bits, OperationType CompareType>
requires SimdBackendLike<SimdBackend<Bits>>
[[nodiscard]]
bool compare_blocks(
    const unsigned char*& x1, const unsigned char*& x2,
    uint32_t& room, int32_t& result
) noexcept;

} // namespace compare

} // namespace detail

inline int32_t strcmp(const char* const x1, const char* const x2) noexcept {
    return detail::compare::compare<detail::OperationType::STR, true>(
        (const unsigned char*)x1, (const unsigned char*)x2
    );
}

inline int32_t strcmp(
    const char* const x1, const char* const x2,
    const uint32_t len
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

inline int32_t strcasecmp(
    const char* const x1, const char* const x2,
    const uint32_t len
) noexcept {
    return detail::compare::compare<detail::OperationType::STRCASE, false>(
        (const unsigned char*)x1, (const unsigned char*)x2, len
    );
}

inline int32_t memcmp(
    const void* const x1, const void* const x2, const uint32_t size
) noexcept {
    return detail::compare::compare<detail::OperationType::MEM, false>(
        (const unsigned char*)x1, (const unsigned char*)x2, size
    );
}

inline uint32_t detail::page_room(const void* const ptr)
noexcept { return K_PAGE_SIZE - ((uint64_t)ptr & K_PAGE_MASK); }

inline uint32_t detail::page_room(
    const void* const ptr1, const void* const ptr2
) noexcept {
    return (uint32_t)(K_PAGE_SIZE - max(
        (uint64_t)ptr1 & K_PAGE_MASK,
        (uint64_t)ptr2 & K_PAGE_MASK
    ));
}

inline unsigned char detail::to_lower_ascii(const unsigned char c)
noexcept {
    return (unsigned char)(c | ((unsigned)(c - 'A') < 26u ? 0x20u : 0x0u));
}

template <typename SimdT>
requires detail::SimdBackendLike<SimdT>
inline SimdT::reg_t detail::lower_reg(const typename SimdT::reg_t v) noexcept {
    /* Get the simd wrapper */
    using simd_t = SimdT;
    using reg_t = simd_t::reg_t;

    /* Shift the range: 'A'..'Z' becomes the lowest 26 values of int8
       ('A' -> -128, 'Z' -> -103). Any other byte falls out of this window */
    const reg_t shifted = simd_t::add_epi8(
        v, simd_t::set1_epi8((char)(0x80 - 'A'))
    );

    /* (-128 + 26) > shifted  <=>  the byte is an upper-case latin letter */
    const reg_t is_upper = simd_t::cmpgt_epi8(
        simd_t::set1_epi8((char)(-128 + 26)), shifted
    );

    /* Set the 0x20 bit only for the letters */
    return simd_t::or_si(v, simd_t::and_si(is_upper, simd_t::set1_epi8(0x20)));
}

template <typename SimdT>
requires detail::SimdBackendLike<SimdT>
inline SimdT::mask_t detail::compare::str_mask(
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
inline SimdT::mask_t detail::compare::str_case_mask(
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
inline SimdT::mask_t detail::compare::mem_mask(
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
inline int32_t detail::compare::compare(
    const unsigned char* x1, const unsigned char* x2,
    uint32_t size
) noexcept {
    /* Check for the equal pointers */
    if (x1 == x2) return 0;

    /* Try to use the SIMD */
    for (;;) {
        /* Check for the zero size */
        if constexpr (!IgnoreSize)
            if (size == 0) return 0;

        /* How many bytes we can safely process in this iteration */
        uint32_t room;
        if constexpr (CompareType == OperationType::MEM)
            room = size;
        else if constexpr (IgnoreSize)
            room = page_room(x1, x2);
        else
            room = min(page_room(x1, x2), size);
        const uint32_t total = room;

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

template <uint32_t Bits, detail::OperationType CompareType>
requires detail::SimdBackendLike<detail::SimdBackend<Bits>>
inline bool detail::compare::compare_blocks(
    const unsigned char*& x1, const unsigned char*& x2,
    uint32_t& room, int32_t& result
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
        const uint32_t index = mask.CountOnesRight();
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
        room -= (uint32_t)sizeof(reg_t);
        x1   += sizeof(reg_t);
        x2   += sizeof(reg_t);
    } while (room >= sizeof(reg_t));

    /* Tail: one overlapping step back,
     * So the load ends exactly at the end of the room.
     * The overlap is already checked:
     * It is equal and has no null-terminator */
    if (room > 0) {
        const uint32_t back = sizeof(reg_t) - room;
        if (compare(x1 - back, x2 - back)) return true;
        x1  += room;
        x2  += room;
        room = 0;
    }

    /* The whole room is consumed and nothing was found */
    return false;
}

} // namespace simd
