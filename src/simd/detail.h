#pragma once

#include "util/minmax.h"

#include <cstdint>
#include <immintrin.h>
#include <unistd.h>

/**
 * A namespace implementing some fast, SIMD-using functions
 * @author Evilur <the.evilur@gmail.com>
 */
namespace simd::detail {

enum class OperationType : uint8_t { STR, STRCASE, MEM };

[[nodiscard]]
size_t page_room(const void* ptr) noexcept;

[[nodiscard]]
size_t page_room(
    const void* ptr1, const void* ptr2
) noexcept;

template <typename SimdT>
[[nodiscard]]
SimdT::reg_t lower_reg(typename SimdT::reg_t v) noexcept;

/********************/
/** Initializations */
/********************/

inline constexpr size_t K_PAGE_SIZE = 4096;
inline constexpr size_t K_PAGE_MASK = K_PAGE_SIZE - 1;

inline size_t page_room(const void* const ptr)
noexcept { return K_PAGE_SIZE - ((size_t)ptr & K_PAGE_MASK); }

inline size_t page_room(
    const void* const ptr1, const void* const ptr2
) noexcept {
    return (size_t)(K_PAGE_SIZE - max(
        (size_t)ptr1 & K_PAGE_MASK,
        (size_t)ptr2 & K_PAGE_MASK
    ));
}

template <typename SimdT>
inline SimdT::reg_t lower_reg(const typename SimdT::reg_t v) noexcept {
    /* Get the simd wrapper */
    using simd_t = SimdT;
    using reg_t = simd_t::reg_t;

    /* Shift the range: 'A'..'Z' becomes the lowest 26 values of int8
       ('A' -> -128, 'Z' -> -103). Any other byte falls out of this window */
    const reg_t shifted = simd_t::add_epi8(
        v, simd_t::set1_epi8((char)(0x80 - 'A'))
    );

    /* (-128 + 26) > shifted  <=>  the byte is an upper-case latin letter */
    const reg_t is_upper = simd_t::cmpgt_epi8(
        simd_t::set1_epi8((char)(-128 + 26)), shifted
    );

    /* Set the 0x20 bit only for the letters */
    return simd_t::or_si(v, simd_t::and_si(is_upper, simd_t::set1_epi8(0x20)));
}

} // namespace simd::detail
