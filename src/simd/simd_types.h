#pragma once

#include "util/arch_traits.h"

#include <cstddef>
#include <immintrin.h>

template <size_t Bits>
struct SimdTypes;

#ifdef SUPPORT_SIMD_SSE2
template <>
struct SimdTypes<128> {
    using regf_t = __m128;
    using regd_t = __m128d;
    using regi_t = __m128i;
    using mask_t = __mmask16;
};
#endif

#ifdef SUPPORT_SIMD_AVX2
template <>
struct SimdTypes<256> {
    using regf_t = __m256;
    using regd_t = __m256d;
    using regi_t = __m256i;
    using mask_t = __mmask32;
};
#endif

#ifdef SUPPORT_SIMD_AVX512
template <>
struct SimdTypes<512> {
    using regf_t = __m512;
    using regd_t = __m512d;
    using regi_t = __m512i;
    using mask_t = __mmask64;
};
#endif
