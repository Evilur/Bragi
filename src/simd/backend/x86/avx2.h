#pragma once

#include "simd/simd.h"

#ifdef SUPPORT_SIMD_AVX2
#define SUPPORT_SIMD_128_BITS

template <>
inline const Simd<256>::regi_t Simd<256>::ZEROS = _mm256_setzero_si256();

template <>
inline const Simd<256>::regi_t Simd<256>::SWAP_CASE = _mm256_set1_epi8(0x20);

template <>
template <size_t Size>
inline Simd<256>::regi_t Simd<256>::Load(const regi_t* const ptr)
noexcept {
    static_assert(std::has_single_bit(Size),
                  "Size number must be a power of two");
    static_assert(Size >= 8 && Size <= 32);

    if constexpr (Size == 32)
        return _mm256_loadu_si256(ptr);
    else if constexpr (Size == 16)
        return _mm256_set_epi64x(
            ((const int64_t*)ptr)[0], ((const int64_t*)ptr)[1], -1LL, -1LL
        );
    else if constexpr (Size == 8)
        return _mm256_set_epi64x(*(const int64_t*)ptr, -1LL, -1LL, -1LL);
}

template <>
template <size_t Size>
__attribute__((no_sanitize("address")))
inline Simd<256>::regi_t Simd<256>::LoadString(const regi_t* const ptr)
noexcept {
    static_assert(std::has_single_bit(Size),
                  "Size number must be a power of two");
    static_assert(Size >= 8 && Size <= 32);

    if constexpr (Size == 32)
        return _mm256_loadu_si256(ptr);
    else if constexpr (Size == 16)
        return _mm256_set_epi64x(
            ((const int64_t*)ptr)[0], ((const int64_t*)ptr)[1], -1LL, -1LL
        );
    else if constexpr (Size == 8)
        return _mm256_set_epi64x(*(const int64_t*)ptr, -1LL, -1LL, -1LL);
}

template <>
inline Simd<256>::regi_t Simd<256>::FillWithChar(const char c)
noexcept { return _mm256_set1_epi8(c); }

template <>
inline Simd<256>::regi_t Simd<256>::ToLower(const regi_t reg) noexcept {
    /* Shift the range: 'A'..'Z' becomes the lowest 26 values of int8
       ('A' -> -128, 'Z' -> -103). Any other byte falls out of this window */
    const regi_t shifted = _mm256_add_epi8(
        reg, FillWithChar((char)(0x80 - 'A'))
    );

    /* (-128 + 26) > shifted  <=>  the byte is an upper-case latin letter */
    const regi_t is_upper = _mm256_cmpgt_epi8(
        FillWithChar((char)(-128 + 26)), shifted
    );

    /* Set the 0x20 bit only for the letters */
    return _mm256_or_si256(reg, _mm256_and_si256(is_upper, SWAP_CASE));
}

template <>
inline Simd<256>::regi_t Simd<256>::CmpeqChar(
    const regi_t x1, const regi_t x2
) noexcept { return _mm256_cmpeq_epi8(x1, x2); }

template <>
inline Simd<256>::regi_t Simd<256>::AndNot(
    const regi_t x1, const regi_t x2
) noexcept { return _mm256_andnot_si256(x1, x2); }

template <>
inline Simd<256>::regi_t Simd<256>::Or(
    const regi_t x1, const regi_t x2
) noexcept { return _mm256_or_si256(x1, x2); }

template <>
inline Simd<256>::mask_t Simd<256>::MoveCharMask(regi_t reg)
noexcept { return (mask_t)_mm256_movemask_epi8(reg); }

#endif // ifdef SUPPORT_SIMD_AVX2
