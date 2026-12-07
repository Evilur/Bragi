#pragma once

#include "simd/simd_types.h"
#include "type/bitmask.h"
#include "util/arch_traits.h"
#include "util/class_traits.h"

#include <cstddef>
#include <cstdint>
#include <type_traits>

/**
 * A special wrapper for simd intrinsic
 * @author Evilur <the.evilur@gmail.com>
 */
template <size_t Bits>
class Simd final {
public:
    static_assert(std::has_single_bit(Bits),
                  "Bits number must be a power of two");
    static_assert(Bits >= 64 && Bits <= 512);

    static constexpr size_t WIDTH = Bits / 8;
    using regf_t = SimdTypes<Bits>::regf_t;
    using regd_t = SimdTypes<Bits>::regd_t;
    using regi_t = SimdTypes<Bits>::regi_t;
    using mask_t = SimdTypes<Bits>::mask_t;

    PREVENT_INSTANTIATION(Simd);

    template <size_t Size = WIDTH>
    static regi_t Load(const regi_t* ptr) noexcept;

    template <size_t Size = WIDTH>
    __attribute__((no_sanitize("address")))
    static regi_t LoadString(const regi_t* ptr) noexcept;

    template <typename T>
    requires (std::is_same_v<T, bool> || std::is_same_v<T, int32_t>)
    static bool FindDiffMemory(regi_t x1, regi_t x2, T& result) noexcept;

    template <typename T>
    requires (std::is_same_v<T, bool> || std::is_same_v<T, int32_t>)
    static bool FindDiffString(regi_t x1, regi_t x2, T& result) noexcept;

    template <typename T>
    requires (std::is_same_v<T, bool> || std::is_same_v<T, int32_t>)
    static bool FindDiffStrcase(regi_t x1, regi_t x2, T& result) noexcept;

private:
    template <typename T>
    requires (std::is_same_v<T, bool> || std::is_same_v<T, int32_t>)
    static bool MaskFindDiff(mask_t mask, T& result) noexcept;

    static regi_t ToLower(regi_t reg) noexcept;
};

template <size_t Bits>
template <typename T>
requires (std::is_same_v<T, bool> || std::is_same_v<T, int32_t>)
inline bool Simd<Bits>::MaskFindDiff(const mask_t mask, T& result) noexcept {
    /* Create a bitmask */
    Bitmask<mask_t> bitmask = mask;

    /* If there is no diffs */
    if (bitmask.All()) return false;

    /* If there is a difference */
    if constexpr (std::is_same_v<T, bool>)
        result = false;
    else if constexpr (std::is_same_v<T, int32_t>)
        result = bitmask.CountOnesRight();
    return true;
}

#include "simd/backend/x86/avx2.h"
#include "simd/backend/x86/sse2.h"

namespace simd
{

inline constexpr size_t sizes[] = { 64, 32, 16, 8 };

inline constexpr size_t registers[] = {
#ifdef SUPPORT_SIMD_64_BITS
    64,
#endif
#ifdef SUPPORT_SIMD_128_BITS
    128,
#endif
#ifdef SUPPORT_SIMD_256_BITS
    256,
#endif
#ifdef SUPPORT_SIMD_512_BITS
    512,
#endif
};

}  // namespace simd
