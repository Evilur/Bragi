#pragma once

#include "util/arch_traits.h"
#include "util/concept_traits.h"

#include <cstdint>
#include <immintrin.h>
#include <cstddef>
#include <type_traits>

template <size_t Bits>
struct SimdBackend;

template <typename T>
concept SimdType = requires(
    const void* ptr,
    typename T::reg_t reg
) {
    typename T::reg_t;
    typename T::mask_t;
    { T::loadu(ptr) }           -> returns<typename T::reg_t>;
    { T::setzero() }            -> returns<typename T::reg_t>;
    { T::cmpeq_epi8(reg, reg) } -> returns<typename T::reg_t>;
    { T::andnot(reg, reg) }     -> returns<typename T::reg_t>;
    { T::movemask_epi8(reg) }   -> returns<typename T::mask_t>;
};

#ifdef ARCH_X86
#define SIMD_DEFINE_BACKEND(BITS, PFX)                                        \
template <>                                                                   \
struct SimdBackend<BITS> {                                                    \
    using reg_t  = __m##BITS##i;                                              \
    using mask_t = std::conditional_t<BITS == 128, uint16_t,                  \
                   std::conditional_t<BITS == 256, uint32_t,                  \
                   std::conditional_t<BITS == 512, uint64_t,                  \
                   uint8_t>>>;                                                \
                                                                              \
    [[nodiscard]]                                                             \
    __attribute__((no_sanitize("address")))                                   \
    static reg_t loadu(const void* p) noexcept                                \
    { return PFX##_loadu_si##BITS((const reg_t*)(p)); }                       \
                                                                              \
    [[nodiscard]]                                                             \
    static reg_t setzero() noexcept                                           \
    { return PFX##_setzero_si##BITS(); }                                      \
                                                                              \
    [[nodiscard]]                                                             \
    static reg_t cmpeq_epi8(reg_t a, reg_t b) noexcept                        \
    { return PFX##_cmpeq_epi8(a, b); }                                        \
                                                                              \
    [[nodiscard]]                                                             \
    static reg_t andnot(reg_t a, reg_t b) noexcept                            \
    { return PFX##_andnot_si##BITS(a, b); }                                   \
                                                                              \
    [[nodiscard]]                                                             \
    static mask_t movemask_epi8(reg_t v) noexcept                             \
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
