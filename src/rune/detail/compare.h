#pragma once

#include "rune/char.h"
#include "rune/detail/detail.h"
#include "simd/memory_page.h"
#include "simd/simd.h"

#include <cstddef>

namespace rune::detail {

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
bool compare_block(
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
                  "Size required");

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
            room = rune::min(memory_page::get_room(x1, x2), size);
        const size_t total = room;

        /* Compare blocks using 64-512 bit registers for 8-64 bytes per time */
        [[maybe_unused]] T result;
        template for (constexpr size_t reg_size : simd::sizes) {
            template for (constexpr size_t bits : simd::registers) {
                if constexpr (bits >= reg_size * 8) {
                    if (compare_block<T, CompareType, bits, reg_size>(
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
inline bool compare_block(
    const unsigned char*& x1, const unsigned char*& x2,
    size_t& room, T& result
) noexcept {
    /* Get the simd wrapper */
    using simd_t = Simd<Bits>;
    using regi_t = simd_t::regi_t;
    using mask_t = simd_t::mask_t;

    /* Less than one register: nothing to do (and nothing to step back into) */
    if (room < Size) return false;

    /* Main loop: whole registers */
    for (; room >= Size; room -= Size, x1 += Size, x2 += Size) {
        /* Load the data to the registers */
        regi_t vx1; regi_t vx2;
        if constexpr (CompareType == OperationType::MEMORY)
            vx1 = simd_t::template Load<Size>((const regi_t*)x1),
            vx2 = simd_t::template Load<Size>((const regi_t*)x2);
        else
            vx1 = simd_t::template LoadString<Size>((const regi_t*)x1),
            vx2 = simd_t::template LoadString<Size>((const regi_t*)x2);

        /* Get the diff reg */
        regi_t diff;
        if constexpr (CompareType == OperationType::MEMORY)
            diff = simd_t::CmpeqChar(vx1, vx2);
        else if constexpr (CompareType == OperationType::STRING)
            diff = simd_t::AndNot(
                simd_t::CmpeqChar(vx1, simd_t::ZEROS),
                simd_t::CmpeqChar(vx1, vx2)
            );
        else if constexpr (CompareType == OperationType::STRCASE)
            diff = simd_t::AndNot(
                simd_t::CmpeqChar(vx1, simd_t::ZEROS),
                simd_t::CmpeqChar(simd_t::ToLower(vx1), simd_t::ToLower(vx2))
            );

        /* Get the difference bitmask */
        const Bitmask<mask_t> mask = simd_t::MoveCharMask(diff);

        /* If there is no difference */
        if (mask.All()) continue;

        /* If there is a difference */
        if constexpr (std::is_same_v<T, bool>) {
            if constexpr (CompareType == OperationType::MEMORY) result = false;
            else {
                /* The index of the difference */
                const uint32_t index = mask.CountOnesRight();

                /* Set the result */
                if constexpr (CompareType == OperationType::STRING)
                    result = (int32_t)x1[index] == (int32_t)x2[index];
                else if constexpr (CompareType == OperationType::STRCASE)
                    result = (int32_t)ascii_to_lower(x1[index]) ==
                             (int32_t)ascii_to_lower(x2[index]);
            }
        } else if constexpr (std::is_same_v<T, int32_t>) {
            /* The index of the difference */
            const uint32_t index = mask.CountOnesRight();

            /* Set the result */
            if constexpr (CompareType == OperationType::MEMORY ||
                          CompareType == OperationType::STRING)
                result = (int32_t)x1[index] - (int32_t)x2[index];
            else if constexpr (CompareType == OperationType::STRCASE)
                result = (int32_t)ascii_to_lower(x1[index]) -
                         (int32_t)ascii_to_lower(x2[index]);
        }

        /* Exit the method with the success code */
        return true;
    }

    /* The whole room is consumed and nothing was found */
    return false;
}

} // namespace rune::detail
