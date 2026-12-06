#pragma once

#include "simd/simd_types.h"
#include "type/bitmask.h"
#include "util/arch_traits.h"
#include "util/class_traits.h"

#include <cstddef>
#include <cstdint>
#include <type_traits>
#include <xmmintrin.h>

/**
 * A special wrapper for simd intrinsic
 * @author Evilur <the.evilur@gmail.com>
 */
template <size_t Bits>
class Simd final {
public:
    static_assert(
        Bits == 128 || Bits == 256  ||
        Bits == 512 || Bits == 1024 ||
        Bits == 2048
    );

    using regf_t = SimdTypes<Bits>::regf_t;
    using regd_t = SimdTypes<Bits>::regd_t;
    using regi_t = SimdTypes<Bits>::regi_t;
    using mask_t = SimdTypes<Bits>::mask_t;

    PREVENT_INSTANTIATION(Simd);

    static regi_t Load(const regi_t* ptr) noexcept;
    template <size_t Size>
    static regi_t Load(const regi_t* ptr) noexcept;

    static regi_t LoadString(const regi_t* ptr) noexcept;
    template <size_t Size>
    static regi_t LoadString(const regi_t* ptr) noexcept;

    template <typename T>
    requires (std::is_same_v<T, bool> || std::is_same_v<T, int32_t>)
    static bool CompareMemory(regi_t x1, regi_t x2, T& result) noexcept;

    template <typename T>
    requires (std::is_same_v<T, bool> || std::is_same_v<T, int32_t>)
    static bool CompareString(regi_t x1, regi_t x2, T& result) noexcept;

    template <typename T>
    requires (std::is_same_v<T, bool> || std::is_same_v<T, int32_t>)
    static bool CompareStrcase(regi_t x1, regi_t x2, T& result) noexcept;

private:
    template <typename T>
    requires (std::is_same_v<T, bool> || std::is_same_v<T, int32_t>)
    static bool MaskDiff(mask_t mask, T& result) noexcept;

    static regi_t ToLower(regi_t reg) noexcept;
};

template <size_t Bits>
template <typename T>
requires (std::is_same_v<T, bool> || std::is_same_v<T, int32_t>)
inline bool Simd<Bits>::MaskDiff(const mask_t mask, T& result) noexcept {
    /* Create a bitmask */
    Bitmask<mask_t> bitmask = mask;

    /* If there is no diffs */
    if (bitmask.All()) return false;

    /* If there is a difference */
    if constexpr (std::is_same_v<T, bool>)
        result = bitmask.CountOnesRight();
    else
        result = false;
    return true;
}

#include "simd/backend/x86/sse2.h"
