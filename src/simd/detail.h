#pragma once

#include "util/arch_traits.h"
#include "util/class_traits.h"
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
namespace simd::detail {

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

/********************/
/** Initializations */
/********************/

inline constexpr uint64_t K_PAGE_SIZE = 4096;
inline constexpr uint64_t K_PAGE_MASK = K_PAGE_SIZE - 1;

inline uint32_t page_room(const void* const ptr)
noexcept { return K_PAGE_SIZE - ((uint64_t)ptr & K_PAGE_MASK); }

inline uint32_t page_room(
    const void* const ptr1, const void* const ptr2
) noexcept {
    return (uint32_t)(K_PAGE_SIZE - max(
        (uint64_t)ptr1 & K_PAGE_MASK,
        (uint64_t)ptr2 & K_PAGE_MASK
    ));
}

inline unsigned char to_lower_ascii(const unsigned char c)
noexcept {
    return (unsigned char)(c | ((unsigned)(c - 'A') < 26u ? 0x20u : 0x0u));
}

template <typename SimdT>
requires SimdBackendLike<SimdT>
inline SimdT::reg_t lower_reg(const typename SimdT::reg_t v) noexcept {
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

} // namespace simd::detail
