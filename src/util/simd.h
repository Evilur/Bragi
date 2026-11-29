#pragma once

#include "type/bitmask.h"
#include "util/arch_traits.h"
#include "util/minmax.h"

#include <cstddef>
#include <cstdint>
#include <immintrin.h>
#include <unistd.h>

/* Check for x86 arch */
#ifdef ARCH_X86

#if (defined(__SSE2__) || defined(_M_X64) || \
    (defined(_M_IX86_FP) && _M_IX86_FP >= 2))
#define SUPPORT_SSE2
#define SUPPORT_WIDTH_16
#endif

#if (defined(__AVX2__) || defined(_M_AVX2))
#define SUPPORT_AVX2
#define SUPPORT_WIDTH_32
#endif

/* For unsupported arches */
#else
#error "Unsupported CPU architecture"
#endif

/**
 * A wrapper for some SIMD operations
 * @author Evilur <the.evilur@gmail.com>
 */
class SIMD final {
public:
    static int32_t StrCmp(
        const unsigned char* x1, const unsigned char* x2, uint32_t len
    ) noexcept;

    static int32_t StrCmp(
        const unsigned char* x1, const unsigned char* x2
    ) noexcept;

    static int32_t MemCmp(
        const unsigned char* x1, const unsigned char* x2, uint32_t size
    ) noexcept;

private:
    inline static const std::uintptr_t PAGE_SIZE = sysconf(_SC_PAGESIZE);
    inline static const std::uintptr_t PAGE_MASK = PAGE_SIZE - 1;

    static bool CanLoad(const unsigned char* ptr, uint32_t width) noexcept;

#ifdef SUPPORT_WIDTH_16
    static uint32_t CompareStrings16(
        const unsigned char* x1, const unsigned char* x2
    ) noexcept;
#endif

#ifdef SUPPORT_WIDTH_32
    static uint32_t CompareStrings32(
        const unsigned char* x1, const unsigned char* x2
    ) noexcept;
#endif

#ifdef SUPPORT_WIDTH_16
    static uint32_t CompareBlocks16(
        const unsigned char* x1, const unsigned char* x2
    ) noexcept;
#endif

#ifdef SUPPORT_WIDTH_32
    static uint32_t CompareBlocks32(
        const unsigned char* x1, const unsigned char* x2
    ) noexcept;
#endif
};

inline int32_t SIMD::StrCmp(
    const unsigned char* x1, const unsigned char* x2, uint32_t len
) noexcept {
    /* Check for the zero length */
    if (len == 0) return 0;

    /* Check for the equal pointers */
    if (x1 == x2) return 0;

#define STRCMP_HANDLE_WIDTH(WIDTH)                                            \
    if (                                                                      \
        len >= WIDTH       &&                                                 \
        CanLoad(x1, WIDTH) &&                                                 \
        CanLoad(x2, WIDTH)                                                    \
    ) {                                                                       \
        /* Get the compare bitmask */                                         \
        const Bitmask<uint##WIDTH##_t> mask = CompareStrings##WIDTH(x1, x2);  \
                                                                              \
        /* If there are all chars equal and no null-terminator */             \
        if (mask.All()) {                                                     \
            len -= WIDTH;                                                     \
            x1  += WIDTH;                                                     \
            x2  += WIDTH;                                                     \
            continue;                                                         \
        }                                                                     \
                                                                              \
        /* Get the difference index */                                        \
        uint32_t index = 0;                                                   \
        while (mask & (1u << index)) ++index;                                 \
                                                                              \
        /* Return the difference */                                           \
        return (int32_t)x1[index] - (int32_t)x2[index];                       \
    }

    while (len > 0) {
        /* Try to use the SIMD */
#ifdef SUPPORT_WIDTH_32
        STRCMP_HANDLE_WIDTH(32);
#endif
#ifdef SUPPORT_WIDTH_16
        STRCMP_HANDLE_WIDTH(16);
#endif
        /* Scalar fallback */
        const uint8_t max = min(16, len);
        for (uint8_t i = 0; i < max; ++i) {
            /* If we found the difference */
            if (x1[i] != x2[i]) return (int32_t)x1[i] - (int32_t)x2[i];

            /* Check for the null-terminator */
            if (x1[i] == '\0') return 0;
        }

        /* Update the length value and the pointers */
        len -= max;
        x1  += max;
        x2  += max;
    }

    /* If the memory buffers are equal */
    return 0;
}

inline int32_t SIMD::StrCmp(
    const unsigned char* x1, const unsigned char* x2
) noexcept {
    /* Check for the equal pointers */
    if (x1 == x2) return 0;

#define STRNCMP_HANDLE_WIDTH(WIDTH)                                           \
    if (                                                                      \
        CanLoad(x1, WIDTH) &&                                                 \
        CanLoad(x2, WIDTH)                                                    \
    ) {                                                                       \
        /* Get the compare bitmask */                                         \
        const Bitmask<uint##WIDTH##_t> mask = CompareStrings##WIDTH(x1, x2);  \
                                                                              \
        /* If there are all chars equal and no null-terminator */             \
        if (mask.All()) {                                                     \
            x1  += WIDTH;                                                     \
            x2  += WIDTH;                                                     \
            continue;                                                         \
        }                                                                     \
                                                                              \
        /* Get the difference index */                                        \
        uint32_t index = 0;                                                   \
        while (mask & (1u << index)) ++index;                                 \
                                                                              \
        /* Return the difference */                                           \
        return (int32_t)x1[index] - (int32_t)x2[index];                       \
    }

    for (;;) {
        /* Try to use the SIMD */
#ifdef SUPPORT_WIDTH_32
        STRNCMP_HANDLE_WIDTH(32);
#endif
#ifdef SUPPORT_WIDTH_16
        STRNCMP_HANDLE_WIDTH(16);
#endif
        /* Scalar fallback */
        const uint8_t max = 16;
        for (uint8_t i = 0; i < max; ++i) {
            /* If we found the difference */
            if (x1[i] != x2[i]) return (int32_t)x1[i] - (int32_t)x2[i];

            /* Check for the null-terminator */
            if (x1[i] == '\0') return 0;
        }

        /* Update the pointers */
        x1  += max;
        x2  += max;
    }
}

inline int32_t SIMD::MemCmp(
    const unsigned char* x1, const unsigned char* x2, uint32_t size
) noexcept {
    /* Check for the zero size */
    if (size == 0) return 0;

    /* Check for the equal pointers */
    if (x1 == x2) return 0;

#define MEMCMP_HANDLE_WIDTH(WIDTH)                                            \
    if (size >= WIDTH) {                                                      \
        /* Get the compare bitmask */                                         \
        const Bitmask<uint##WIDTH##_t> mask = CompareBlocks##WIDTH(x1, x2);   \
                                                                              \
        /* If there are all chars equal and no null-terminator */             \
        if (mask.All()) {                                                     \
            size -= WIDTH;                                                    \
            x1   += WIDTH;                                                    \
            x2   += WIDTH;                                                    \
            continue;                                                         \
        }                                                                     \
                                                                              \
        /* Get the difference index */                                        \
        uint32_t index = 0;                                                   \
        while (mask & (1u << index)) ++index;                                 \
                                                                              \
        /* Return the difference */                                           \
        return (int32_t)x1[index] - (int32_t)x2[index];                       \
    }

    while (size > 0) {
        /* Try to use the SIMD */
#ifdef SUPPORT_WIDTH_32
        MEMCMP_HANDLE_WIDTH(32);
#endif
#ifdef SUPPORT_WIDTH_16
        MEMCMP_HANDLE_WIDTH(16);
#endif
        /* Scalar fallback */
        for (uint8_t i = 0; i < size; ++i) {
            /* If we found the difference */
            if (x1[i] != x2[i]) return (int32_t)x1[i] - (int32_t)x2[i];
        }

        /* If the memory buffers are equal */
        return 0;
    }

    /* Fallback result */
    return 0;
}

inline bool SIMD::CanLoad(const unsigned char* const ptr, const uint32_t width)
noexcept { return ((std::uintptr_t)ptr & PAGE_MASK) <= (PAGE_SIZE - width); }

#ifdef SUPPORT_WIDTH_16
#ifdef SUPPORT_SSE2
__attribute__((no_sanitize("address")))
inline uint32_t SIMD::CompareStrings16(
    const unsigned char* const x1, const unsigned char* const x2
) noexcept {
    /* Load the data to the reg */
    const __m128i vx1 = _mm_loadu_si128((const __m128i*)x1);
    const __m128i vx2 = _mm_loadu_si128((const __m128i*)x2);

    /* Compare two sides */
    const __m128i zero = _mm_setzero_si128();
    const __m128i equal = _mm_cmpeq_epi8(vx1, vx2);
    const __m128i is_zero = _mm_cmpeq_epi8(vx1, zero);

    /* Join two compare results to the common mask, and return it */
    const __m128i good = _mm_andnot_si128(is_zero, equal);
    return (uint32_t)_mm_movemask_epi8(good);
}
#endif
#endif

#ifdef SUPPORT_WIDTH_32
#ifdef SUPPORT_AVX2
__attribute__((no_sanitize("address")))
inline uint32_t SIMD::CompareStrings32(
    const unsigned char* const x1, const unsigned char* const x2
) noexcept {
    /* Load the data to the reg */
    const __m256i vx1 = _mm256_loadu_si256((const __m256i*)x1);
    const __m256i vx2 = _mm256_loadu_si256((const __m256i*)x2);

    /* Compare two sides */
    const __m256i zero = _mm256_setzero_si256();
    const __m256i equal = _mm256_cmpeq_epi8(vx1, vx2);
    const __m256i is_zero = _mm256_cmpeq_epi8(vx1, zero);

    /* Join two compare results to the common mask and return it */
    const __m256i good = _mm256_andnot_si256(is_zero, equal);
    return (uint32_t)_mm256_movemask_epi8(good);
}
#endif
#endif

#ifdef SUPPORT_WIDTH_16
#ifdef SUPPORT_SSE2
inline uint32_t SIMD::CompareBlocks16(
    const unsigned char* const x1, const unsigned char* const x2
) noexcept {
    /* Load the data to the reg */
    const __m128i vx1 = _mm_loadu_si128((const __m128i*)x1);
    const __m128i vx2 = _mm_loadu_si128((const __m128i*)x2);

    /* Compare two sides */
    const __m128i equal = _mm_cmpeq_epi8(vx1, vx2);

    /* Return the mask */
    return (uint32_t)_mm_movemask_epi8(equal);
}
#endif
#endif

#ifdef SUPPORT_WIDTH_32
#ifdef SUPPORT_AVX2
inline uint32_t SIMD::CompareBlocks32(
    const unsigned char* const x1, const unsigned char* const x2
) noexcept {
    /* Load the data to the reg */
    const __m256i vx1 = _mm256_loadu_si256((const __m256i*)x1);
    const __m256i vx2 = _mm256_loadu_si256((const __m256i*)x2);

    /* Compare two sides */
    const __m256i equal = _mm256_cmpeq_epi8(vx1, vx2);

    /* Return the mask */
    return (uint32_t)_mm256_movemask_epi8(equal);
}
#endif
#endif
