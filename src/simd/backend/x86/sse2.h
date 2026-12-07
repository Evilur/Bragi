#pragma once

#include "simd/simd.h"

#ifdef SUPPORT_SIMD_SSE2
#define SUPPORT_SIMD_128_BITS

template <>
template <size_t Size>
inline Simd<128>::regi_t Simd<128>::Load(const regi_t* const ptr)
noexcept {
    static_assert(std::has_single_bit(Size),
                  "Size number must be a power of two");
    static_assert(Size >= 8 && Size <= 16);

    if constexpr (Size == 16)
        return _mm_loadu_si128(ptr);
    else if constexpr (Size == 8)
        return _mm_set_epi64x(*(const int64_t*)ptr, -1LL);
}

template <>
template <size_t Size>
__attribute__((no_sanitize("address")))
inline Simd<128>::regi_t Simd<128>::LoadString(const regi_t* const ptr)
noexcept {
    static_assert(std::has_single_bit(Size),
                  "Size number must be a power of two");
    static_assert(Size >= 8 && Size <= 16);

    if constexpr (Size == 16)
        return _mm_loadu_si128(ptr);
    else if constexpr (Size == 8)
        return _mm_set_epi64x(*(const int64_t*)ptr, -1LL);
}

template <>
template <typename T>
requires (std::is_same_v<T, bool> || std::is_same_v<T, int32_t>)
inline bool Simd<128>::FindDiffMemory(
    const regi_t x1, const regi_t x2, T& result
) noexcept {
    return MaskFindDiff<T>(_mm_movemask_epi8(_mm_cmpeq_epi8(x1, x2)), result);
}

template <>
template <typename T>
requires (std::is_same_v<T, bool> || std::is_same_v<T, int32_t>)
inline bool Simd<128>::FindDiffString(
    const regi_t x1, const regi_t x2, T& result
) noexcept {
    return MaskFindDiff<T>(
        _mm_movemask_epi8(
            _mm_andnot_si128(
                _mm_cmpeq_epi8(x1, _mm_setzero_si128()),
                _mm_cmpeq_epi8(x1, x2)
            )
        ), result);
}

template <>
template <typename T>
requires (std::is_same_v<T, bool> || std::is_same_v<T, int32_t>)
inline bool Simd<128>::FindDiffStrcase(
    const regi_t x1, const regi_t x2, T& result
) noexcept {
    return MaskFindDiff<T>(
        _mm_movemask_epi8(
            _mm_andnot_si128(
                _mm_cmpeq_epi8(x1, _mm_setzero_si128()),
                _mm_cmpeq_epi8(ToLower(x1), ToLower(x2))
            )
        ), result);
}

template <>
inline Simd<128>::regi_t Simd<128>::ToLower(const regi_t reg) noexcept {
    /* Shift the range: 'A'..'Z' becomes the lowest 26 values of int8
       ('A' -> -128, 'Z' -> -103). Any other byte falls out of this window */
    const regi_t shifted = _mm_add_epi8(
        reg, _mm_set1_epi8((char)(0x80 - 'A'))
    );

    /* (-128 + 26) > shifted  <=>  the byte is an upper-case latin letter */
    const regi_t is_upper = _mm_cmpgt_epi8(
        _mm_set1_epi8((char)(-128 + 26)), shifted
    );

    /* Set the 0x20 bit only for the letters */
    return _mm_or_si128(reg, _mm_and_si128(is_upper, _mm_set1_epi8(0x20)));
}

#endif // ifdef SUPPORT_SIMD_SSE2
