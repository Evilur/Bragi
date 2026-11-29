#pragma once

#include "simd/simd_wrapper.h"
#include "type/bitmask.h"
#include "util/arch_traits.h"

#include <cstdint>
#include <immintrin.h>
#include <unistd.h>

/**
 * A wrapper for some SIMD operations
 * @author Evilur <the.evilur@gmail.com>
 */
class SIMD final {
public:
    static int32_t StrCmp(
        const unsigned char* x1, const unsigned char* x2
    ) noexcept;

    static int32_t StrCmp(
        const unsigned char* x1, const unsigned char* x2,
        uint32_t len
    ) noexcept;

    static int32_t MemCmp(
        const unsigned char* x1, const unsigned char* x2,
        uint32_t size
    ) noexcept;

private:
    inline static const std::uintptr_t PAGE_SIZE = sysconf(_SC_PAGESIZE);
    inline static const std::uintptr_t PAGE_MASK = PAGE_SIZE - 1;

    static bool CanLoad(const void* ptr, uint32_t width) noexcept;

    template <bool IsString, bool IgnoreSize>
    static int32_t Compare(
        const unsigned char* x1, const unsigned char* x2,
        uint32_t size
    ) noexcept;

    template <uint32_t Bits, bool IsString, bool IgnoreSize>
    requires SimdType<SimdBackend<Bits>>
    static bool CompareBlocks(
        const unsigned char*& x1, const unsigned char*& x2,
        uint32_t& size, int32_t& result
    ) noexcept;
};

inline int32_t SIMD::StrCmp(
    const unsigned char* const x1, const unsigned char* const x2
) noexcept { return Compare<true, true>(x1, x2, UINT32_MAX); }

inline int32_t SIMD::StrCmp(
    const unsigned char* x1, const unsigned char* x2, uint32_t len
) noexcept { return Compare<true, false>(x1, x2, len); }

inline int32_t SIMD::MemCmp(
    const unsigned char* x1, const unsigned char* x2, uint32_t size
) noexcept { return Compare<false, false>(x1, x2, size); }

inline bool SIMD::CanLoad(const void* const ptr, const uint32_t width)
noexcept { return ((std::uintptr_t)ptr & PAGE_MASK) <= (PAGE_SIZE - width); }

template <bool IsString, bool IgnoreSize>
inline int32_t SIMD::Compare(
    const unsigned char* x1, const unsigned char* x2,
    uint32_t size
) noexcept {
    /* Check for the zero size */
    if (size == 0) return 0;

    /* Check for the equal pointers */
    if (x1 == x2) return 0;

    /* Try to use the SIMD */
    {
        int32_t result;
#ifdef SUPPORT_AVX2
        if (CompareBlocks<256, IsString, IgnoreSize>(x1, x2, size, result))
            return result;
#endif
#ifdef SUPPORT_SSE2
        if (CompareBlocks<128, IsString, IgnoreSize>(x1, x2, size, result))
            return result;
#endif
    }

    /* Scalar fallback */
    for (; size > 0; --size, ++x1, ++x2) {
        /* If we found the difference */
        if (*x1 != *x2) return (int32_t)*x1 - (int32_t)*x2;

        /* Check for the null-terminator */
        if constexpr (IsString) if (*x1 == '\0') return 0;
    }

    /* Buffers are equal */
    return 0;
}

template <uint32_t Bits, bool IsString, bool IgnoreSize>
requires SimdType<SimdBackend<Bits>>
inline bool SIMD::CompareBlocks(
    const unsigned char*& x1, const unsigned char*& x2,
    uint32_t& size, int32_t& result
) noexcept {
    /* Get the simd wrapper */
    using simd = SimdBackend<Bits>;
    using reg_t = simd::reg_t;
    using mask_t = simd::mask_t;

    /* Condition to check if we can use the SIMD */
    auto can_fit = [&]() constexpr -> bool
    { return size >= sizeof(reg_t); };
    auto can_load = [&]() constexpr -> bool
    { return CanLoad(x1, sizeof(reg_t)) && CanLoad(x2, sizeof(reg_t)); };
    auto can_use = [&]() constexpr -> bool {
        if constexpr (IgnoreSize) {
            return can_load();
        } else {
            if constexpr (IsString)
                return (can_fit() && can_load());
            else
                return can_fit();
        }
    };

    /* While we can use the SIMD */
    while (can_use()) {
        /* Load the data to the reg */
        const reg_t vx1 = simd::loadu(x1);
        const reg_t vx2 = simd::loadu(x2);

        /* Compare two sides */
        const reg_t equal = simd::cmpeq_epi8(vx1, vx2);

        /* Save the equal mask here */
        Bitmask<mask_t> mask;

        /* Check for a string */
        if constexpr (IsString) {
            /* Compare for a null-terminator */
            const reg_t zero = simd::setzero();
            const reg_t is_zero = simd::cmpeq_epi8(vx1, zero);

            /* Merge the equal and is_zero regs and get the common mask */
            const reg_t good = simd::andnot(is_zero, equal);
            mask = simd::movemask_epi8(good);
        } else {
            /* Get the equal mask */
            mask = simd::movemask_epi8(equal);
        }

        /* If there are all chars equal and no null-terminator */
        if (mask.All()) {
            size -= sizeof(reg_t);
            x1 += sizeof(reg_t);
            x2 += sizeof(reg_t);
            continue;
        }

        /* Get the difference index */
        uint32_t index = 0;
        while (mask & (1u << index)) ++index;

        /* Return the difference */
        result = (int32_t)x1[index] - (int32_t)x2[index];
        return true;
    }

    /* If we haven't found the difference or a null-terminator */
    return false;
}
