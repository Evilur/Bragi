#pragma once

#include "simd/simd.h"

#ifdef SUPPORT_SIMD_AVX2
#define SUPPORT_SIMD_256_BITS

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
template <typename T>
requires (std::is_same_v<T, bool> || std::is_same_v<T, int32_t>)
inline bool Simd<256>::FindDiffMemory(
    const regi_t x1, const regi_t x2, T& result
) noexcept {
    return MaskFindDiff<T>(
        _mm256_movemask_epi8(_mm256_cmpeq_epi8(x1, x2)), result
    );
}

template <>
template <typename T>
requires (std::is_same_v<T, bool> || std::is_same_v<T, int32_t>)
inline bool Simd<256>::FindDiffString(
    const regi_t x1, const regi_t x2, T& result
) noexcept {
    return MaskFindDiff<T>(
        _mm256_movemask_epi8(
            _mm256_andnot_si256(
                _mm256_cmpeq_epi8(x1, _mm256_setzero_si256()),
                _mm256_cmpeq_epi8(x1, x2)
            )
        ), result);
}

template <>
template <typename T>
requires (std::is_same_v<T, bool> || std::is_same_v<T, int32_t>)
inline bool Simd<256>::FindDiffStrcase(
    const regi_t x1, const regi_t x2, T& result
) noexcept {
    return MaskFindDiff<T>(
        _mm256_movemask_epi8(
            _mm256_andnot_si256(
                _mm256_cmpeq_epi8(x1, _mm256_setzero_si256()),
                _mm256_cmpeq_epi8(ToLower(x1), ToLower(x2))
            )
        ), result);
}

template <>
inline Simd<256>::regi_t Simd<256>::ToLower(const regi_t reg) noexcept {
    /* Shift the range: 'A'..'Z' becomes the lowest 26 values of int8
       ('A' -> -128, 'Z' -> -103). Any other byte falls out of this window */
    const regi_t shifted = _mm256_add_epi8(
        reg, _mm256_set1_epi8((char)(0x80 - 'A'))
    );

    /* (-128 + 26) > shifted  <=>  the byte is an upper-case latin letter */
    const regi_t is_upper = _mm256_cmpgt_epi8(
        _mm256_set1_epi8((char)(-128 + 26)), shifted
    );

    /* Set the 0x20 bit only for the letters */
    return _mm256_or_si256(
        reg, _mm256_and_si256(is_upper, _mm256_set1_epi8(0x20))
    );
}

#endif // ifdef SUPPORT_SIMD_AVX2
