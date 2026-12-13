#pragma once

#include "simd/simd_types.h"
#include "trait/arch_traits.h"
#include "trait/class_traits.h"
#include "type/bitmask.h"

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
    static_assert(Bits >= 128 && Bits <= 512);

    static constexpr size_t WIDTH = Bits / 8;
    using regf_t = SimdTypes<Bits>::regf_t;
    using regd_t = SimdTypes<Bits>::regd_t;
    using regi_t = SimdTypes<Bits>::regi_t;
    using mask_t = SimdTypes<Bits>::mask_t;

    const static regi_t ZEROS;
    const static regi_t SWAP_CASE;

    PREVENT_INSTANTIATION(Simd);

    template <size_t Size = WIDTH>
    [[nodiscard]]
    static regi_t Load(const regi_t* ptr) noexcept;

    template <size_t Size = WIDTH>
    [[nodiscard]]
    __attribute__((no_sanitize("address")))
    static regi_t LoadString(const regi_t* ptr) noexcept;

    [[nodiscard]]
    static regi_t FillWithChar(char c) noexcept;

    [[nodiscard]]
    static regi_t ToLower(regi_t reg) noexcept;

    [[nodiscard]]
    static regi_t CmpeqChar(regi_t x1, regi_t x2) noexcept;

    [[nodiscard]]
    static regi_t AndNot(regi_t x1, regi_t x2) noexcept;

    [[nodiscard]]
    static regi_t Or(regi_t x1, regi_t x2) noexcept;

    [[nodiscard]]
    static mask_t MoveCharMask(regi_t reg) noexcept;
};

//#include "simd/backend/x86/avx2.h"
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
