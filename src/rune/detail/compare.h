#pragma once

#include "rune/char.h"
#include "rune/detail/detail.h"
#include "simd/memory_page.h"
#include "simd/simd.h"

#include <cstddef>

namespace rune::detail::compare {

template <typename T, OperationType CompareType, bool IgnoreSize>
requires (std::is_same_v<T, bool> || std::is_same_v<T, int32_t>)
[[nodiscard]]
T compare(
    const unsigned char* x1, const unsigned char* x2,
    [[maybe_unused]] size_t size = 0
) noexcept;

template <typename T, OperationType CompareType, size_t Bits, size_t Size>
requires (std::is_same_v<T, bool> || std::is_same_v<T, int32_t>)
[[nodiscard]]
bool find_block_diff(
    const unsigned char*& x1, const unsigned char*& x2,
    size_t& room, T& result
) noexcept;

/********************/
/** Initializations */
/********************/

template <typename T, detail::OperationType CompareType, bool IgnoreSize>
requires (std::is_same_v<T, bool> || std::is_same_v<T, int32_t>)
inline T compare(
    const unsigned char* x1, const unsigned char* x2,
    [[maybe_unused]] size_t size
) noexcept {
    static_assert(CompareType != OperationType::MEMORY || !IgnoreSize,
                  "memcmp needs the size");

    /* Check for the equal pointers */
    if (x1 == x2) {
        if constexpr (std::is_same_v<T, bool>)
            return true;
        else if constexpr (std::is_same_v<T, int32_t>)
            return 0;
    }

    /* Try to use the SIMD */
    for (;;) {
        /* Check for the zero size */
        if constexpr (!IgnoreSize) {
            if (size == 0) {
                if constexpr (std::is_same_v<T, bool>)
                    return true;
                else if constexpr (std::is_same_v<T, int32_t>)
                    return 0;
            }
        }

        /* How many bytes we can safely process in this iteration */
        size_t room;
        if constexpr (CompareType == OperationType::MEMORY)
            room = size;
        else if constexpr (IgnoreSize)
            room = memory_page::get_room(x1, x2);
        else
            room = min(memory_page::get_room(x1, x2), size);
        const size_t total = room;

        /* Compare blocks using 64-512 bit registers for 8-64 bytes per time */
        [[maybe_unused]] T result;
        template for (constexpr size_t size : simd::sizes) {
            template for (constexpr size_t bits : simd::registers) {
                if constexpr (bits >= size * 8) {
                    if (find_block_diff<T, CompareType, bits, size>(
                        x1, x2, room, result))
                        return result;
                    break;
                }
            }
        }

        /* Scalar tail: the rest of the room (less than one register) */
        for (; room > 0; --room, ++x1, ++x2) {
            /* If we found the difference */
            if (*x1 != *x2) {
                /* For ignore case compare */
                if constexpr (CompareType == OperationType::STRCASE) {
                    /* Check for a swapped case of ascii alphabet */
                    if (const unsigned char c1 = rune::ascii_to_lower(*x1),
                                            c2 = rune::ascii_to_lower(*x2);
                        c1 != c2
                    ) {
                        if constexpr (std::is_same_v<T, bool>)
                            return false;
                        else if constexpr (std::is_same_v<T, int32_t>)
                            return (int32_t)c1 - (int32_t)c2;
                    }
                }

                /* For regular compare */
                else {
                    if constexpr (std::is_same_v<T, bool>)
                        return false;
                    else if constexpr (std::is_same_v<T, int32_t>)
                        return (int32_t)*x1 - (int32_t)*x2;
                }
            }

            /* Check for the null-terminator */
            if constexpr (CompareType != OperationType::MEMORY) {
                if (*x1 == '\0') {
                    if constexpr (std::is_same_v<T, bool>)
                        return true;
                    else if constexpr (std::is_same_v<T, int32_t>)
                        return 0;
                }
            }
        }

        /* We have consumed exactly total bytes */
        if constexpr (!IgnoreSize) size -= total;
    }
}

template <typename T, OperationType CompareType, size_t Bits, size_t Size>
requires (std::is_same_v<T, bool> || std::is_same_v<T, int32_t>)
inline bool find_block_diff(
    const unsigned char*& x1, const unsigned char*& x2,
    size_t& room, T& result
) noexcept {
    /* Get the simd wrapper */
    using simd_t = Simd<Bits>;
    using regi_t = simd_t::regi_t;

    /* Less than one register: nothing to do (and nothing to step back into) */
    if (room < Size) return false;

    /* Main loop: whole registers (the same as it was before) */
    for (;;) {
        /* Load the data to the registers */
        regi_t vx1; regi_t vx2;
        if constexpr (CompareType == OperationType::MEMORY)
            vx1 = simd_t::template Load<Size>((const regi_t*)x1),
            vx2 = simd_t::template Load<Size>((const regi_t*)x2);
        else
            vx1 = simd_t::template LoadString<Size>((const regi_t*)x1),
            vx2 = simd_t::template LoadString<Size>((const regi_t*)x2);

        /* Try to find the difference */
        if constexpr (CompareType == OperationType::MEMORY) {
            if (simd_t::template FindDiffMemory<T>(vx1, vx2, result)) {
                if constexpr (std::is_same_v<T, int32_t>)
                    result = (int32_t)x1[result] - (int32_t)x2[result];
                return true;
            }
        } else if constexpr (CompareType == OperationType::STRING) {
            if (simd_t::template FindDiffString<T>(vx1, vx2, result)) {
                if constexpr (std::is_same_v<T, int32_t>)
                    result = (int32_t)x1[result] - (int32_t)x2[result];
                return true;
            }
        } else if constexpr (CompareType == OperationType::STRCASE) {
            if (simd_t::template FindDiffStrcase<T>(vx1, vx2, result)) {
                if constexpr (std::is_same_v<T, int32_t>)
                    result = (int32_t)ascii_to_lower(x1[result]) -
                             (int32_t)ascii_to_lower(x2[result]);
                return true;
            }
        }

        /* Update the size value and the pointers */
        room -= Size;
        x1   += Size;
        x2   += Size;

        /* The whole room is consumed and nothing was found */
        if (room < Size) return false;
    }
}

} // namespace rune::detail::compare
