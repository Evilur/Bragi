#pragma once

#include "type/bitmask.h"
#include "util/arch_traits.h"
#include "util/concept_traits.h"
#include "util/minmax.h"

#include <cstdint>
#include <immintrin.h>
#include <unistd.h>
#include <type_traits>

namespace simd_detail {
template <uint32_t Bits>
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
struct SimdBackend<BITS> final {                                              \
    PREVENT_COPY_AND_MOVE(SimdBackend);                                       \
                                                                              \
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
};

/**
 * A wrapper for some SIMD operations
 * @author Evilur <the.evilur@gmail.com>
 */
class SIMD final {
public:
    PREVENT_COPY_AND_MOVE(SIMD);

    [[nodiscard]]
    static int32_t StrCmp(
        const unsigned char* x1, const unsigned char* x2
    ) noexcept;

    [[nodiscard]]
    static int32_t StrCmp(
        const unsigned char* x1, const unsigned char* x2,
        uint32_t len
    ) noexcept;

    [[nodiscard]]
    static int32_t MemCmp(
        const void* x1, const void* x2, uint32_t size
    ) noexcept;

private:
    static constexpr std::uintptr_t K_PAGE_SIZE = 4096;
    static constexpr std::uintptr_t K_PAGE_MASK = K_PAGE_SIZE - 1;

    enum CompareType : uint8_t {
        STRING_COMPARE,
        STRING_LOWER_CASE_COMPARE,
        RAW_BUFFER_COMPARE
    };

    [[nodiscard]]
    static uint32_t PageRoom(const void* ptr) noexcept;

    [[nodiscard]]
    static uint32_t PageRoom(
        const void* ptr1, const void* ptr2
    ) noexcept;

    template <typename SimdT>
    requires simd_detail::SimdType<SimdT>
    [[nodiscard]]
    static SimdT::mask_t StringMask(
        const SimdT::reg_t vx1,
        const SimdT::reg_t vx2
    ) noexcept;

    template <typename SimdT>
    requires simd_detail::SimdType<SimdT>
    [[nodiscard]]
    static SimdT::mask_t StringLowerCaseMask(
        const SimdT::reg_t vx1,
        const SimdT::reg_t vx2
    ) noexcept;

    template <typename SimdT>
    requires simd_detail::SimdType<SimdT>
    [[nodiscard]]
    static SimdT::mask_t RawBufferMask(
        const SimdT::reg_t vx1,
        const SimdT::reg_t vx2
    ) noexcept;

    template <CompareType CompareTypeE, bool IgnoreSize>
    [[nodiscard]]
    static int32_t Compare(
        const unsigned char* x1, const unsigned char* x2,
        uint32_t size = 0
    ) noexcept;

    template <uint32_t Bits, CompareType CompareTypeE>
    requires simd_detail::SimdType<simd_detail::SimdBackend<Bits>>
    [[nodiscard]]
    static bool CompareBlocks(
        const unsigned char*& x1, const unsigned char*& x2,
        uint32_t& room, int32_t& result
    ) noexcept;
};

inline int32_t SIMD::StrCmp(
    const unsigned char* const x1, const unsigned char* const x2
) noexcept { return Compare<STRING_COMPARE, true>(x1, x2); }

inline int32_t SIMD::StrCmp(
    const unsigned char* const x1, const unsigned char* const x2,
    const uint32_t len
) noexcept { return Compare<STRING_COMPARE, false>(x1, x2, len); }

inline int32_t SIMD::MemCmp(
    const void* const x1, const void* const x2, const uint32_t size
) noexcept {
    return Compare<RAW_BUFFER_COMPARE, false>(
        (const unsigned char*)x1, (const unsigned char*)x2, size
    );
}

inline uint32_t SIMD::PageRoom(const void* const ptr)
noexcept { return K_PAGE_SIZE - ((std::uintptr_t)ptr & K_PAGE_MASK); }

inline uint32_t SIMD::PageRoom(
    const void* const ptr1, const void* const ptr2
) noexcept {
    const std::uintptr_t offset = max(
        (std::uintptr_t)ptr1 & K_PAGE_MASK,
        (std::uintptr_t)ptr2 & K_PAGE_MASK
    );
    return K_PAGE_SIZE - offset;
}

template <typename SimdT>
requires simd_detail::SimdType<SimdT>
[[nodiscard]]
inline SimdT::mask_t SIMD::StringMask(
    const SimdT::reg_t vx1,
    const SimdT::reg_t vx2
) noexcept {
    /* Get the simd wrapper */
    using simd = SimdT;
    using reg_t = simd::reg_t;

    /* Compare two sides */
    const reg_t equal = simd::cmpeq_epi8(vx1, vx2);

    /* Compare for a null-terminator */
    const reg_t zero = simd::setzero();
    const reg_t is_zero = simd::cmpeq_epi8(vx1, zero);

    /* Merge the equal and is_zero regs and get the common mask */
    const reg_t good = simd::andnot(is_zero, equal);
    return simd::movemask_epi8(good);
}

template <typename SimdT>
requires simd_detail::SimdType<SimdT>
[[nodiscard]]
inline SimdT::mask_t SIMD::StringLowerCaseMask(
    const SimdT::reg_t vx1,
    const SimdT::reg_t vx2
) noexcept {
    return 0x0;
}

template <typename SimdT>
requires simd_detail::SimdType<SimdT>
[[nodiscard]]
inline SimdT::mask_t SIMD::RawBufferMask(
    const SimdT::reg_t vx1,
    const SimdT::reg_t vx2
) noexcept {
    /* Get the simd wrapper */
    using simd = SimdT;
    using reg_t = simd::reg_t;

    /* Compare two sides */
    const reg_t equal = simd::cmpeq_epi8(vx1, vx2);

    /* Return the 'equal' mask */
    return simd::movemask_epi8(equal);
}

template <SIMD::CompareType CompareTypeE, bool IgnoreSize>
inline int32_t SIMD::Compare(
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
        if constexpr (CompareTypeE == RAW_BUFFER_COMPARE)
            room = size;
        else if constexpr (IgnoreSize)
            room = PageRoom(x1, x2);
        else
            room = min(PageRoom(x1, x2), size);
        const uint32_t total = room;

        int32_t result;
#ifdef SUPPORT_AVX2
        if (CompareBlocks<256, CompareTypeE>(x1, x2, room, result))
            return result;
#endif
#ifdef SUPPORT_SSE2
        if (CompareBlocks<128, CompareTypeE>(x1, x2, room, result))
            return result;
#endif
        /* Scalar tail: the rest of the room (less than one register) */
        for (; room > 0; --room, ++x1, ++x2) {
            /* If we found the difference */
            if (*x1 != *x2) return (int32_t)*x1 - (int32_t)*x2;

            /* Check for the null-terminator */
            if constexpr (CompareTypeE != RAW_BUFFER_COMPARE)
                if (*x1 == '\0') return 0;
        }

        /* We have consumed exactly total bytes */
        if constexpr (!IgnoreSize) size -= total;
    }
}

template <uint32_t Bits, SIMD::CompareType CompareTypeE>
requires simd_detail::SimdType<simd_detail::SimdBackend<Bits>>
inline bool SIMD::CompareBlocks(
    const unsigned char*& x1, const unsigned char*& x2,
    uint32_t& room, int32_t& result
) noexcept {
    /* Get the simd wrapper */
    using simd = simd_detail::SimdBackend<Bits>;
    using reg_t = simd::reg_t;
    using mask_t = simd::mask_t;

    /* Less than one register: nothing to do (and nothing to step back into) */
    if (room < sizeof(reg_t)) return false;

    /* Compare one register. Returns true if we found the difference
       or the null-terminator (the result is saved in this case) */
    const auto compare = [&result](
        const unsigned char* ptr1,
        const unsigned char* ptr2
    ) constexpr noexcept -> bool {
        /* Load the data to the reg */
        const reg_t vx1 = simd::loadu(ptr1);
        const reg_t vx2 = simd::loadu(ptr2);

        /* Save the equal mask here */
        Bitmask<mask_t> mask;
        if constexpr (CompareTypeE == STRING_COMPARE)
            mask = StringMask<simd>(vx1, vx2);
        else if constexpr (CompareTypeE == STRING_LOWER_CASE_COMPARE)
            mask = StringLowerCaseMask<simd>(vx1, vx2);
        else
            mask = RawBufferMask<simd>(vx1, vx2);

        /* All chars are equal and there is no null-terminator */
        if (mask.All()) return false;

        /* Save the difference */
        const uint32_t index = mask.CountOnesRight();
        result = (int32_t)ptr1[index] - (int32_t)ptr2[index];
        return true;
    };

    /* Main loop: whole registers (the same as it was before) */
    do {
        if (compare(x1, x2)) return true;
        room -= sizeof(reg_t);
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
