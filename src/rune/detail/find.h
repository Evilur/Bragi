#pragma once

#include "rune/detail/detail.h"
#include "simd/memory_page.h"
#include "simd/simd.h"
#include <cstddef>

namespace rune::detail {

[[nodiscard]]
size_t strlen(const char* str) noexcept;

[[nodiscard]]
size_t strnlen(const char* str, size_t size) noexcept;

template <typename T, OperationType FindType, bool IgnoreSize>
requires (
    (
        std::is_same_v<T, const signed char> ||
        std::is_same_v<T, signed char> ||
        std::is_same_v<T, const unsigned char> ||
        std::is_same_v<T, unsigned char>
    ) &&
    (FindType == OperationType::STRING || FindType == OperationType::MEMORY)
)
[[nodiscard]]
T* find_chr(
    const T* string, unsigned char c, [[maybe_unused]] size_t size = 0
) noexcept;

template <typename T, OperationType FindType, size_t Bits, size_t Size>
requires (
    (
        std::is_same_v<T, const signed char> ||
        std::is_same_v<T, signed char> ||
        std::is_same_v<T, const unsigned char> ||
        std::is_same_v<T, unsigned char>
    ) &&
    (FindType == OperationType::STRING || FindType == OperationType::MEMORY)
)
[[nodiscard]]
bool find_chr_in_block(
    const T*& ptr, unsigned char c, size_t& room, const T*& result
) noexcept;

/********************/
/** Initializations */
/********************/

template <typename T, OperationType FindType, bool IgnoreSize>
requires (
    (
        std::is_same_v<T, const signed char> ||
        std::is_same_v<T, signed char> ||
        std::is_same_v<T, const unsigned char> ||
        std::is_same_v<T, unsigned char>
    ) &&
    (FindType == OperationType::STRING || FindType == OperationType::MEMORY)
)
inline T* find_chr(
    const T* string, const unsigned char c, [[maybe_unused]] size_t size
) noexcept {
    static_assert(FindType != OperationType::MEMORY || !IgnoreSize,
                  "Size required");

    /* Try to use the SIMD */
    for (;;) {
        /* Check for the zero size */
        if constexpr (!IgnoreSize)
            if (size == 0) return nullptr;

        /* How many bytes we can safely process in this iteration */
        size_t room;
        if constexpr (FindType == OperationType::MEMORY)
            room = size;
        else if constexpr (IgnoreSize)
            room = memory_page::get_room(string);
        else
            room = min(memory_page::get_room(string), size);
        const size_t total = room;

        /* Try to find the char in blocks using 64-512 bit registers
         * For 8-64 bytes per time */
        [[maybe_unused]] const unsigned char* result;
        template for (constexpr size_t size : simd::sizes) {
            template for (constexpr size_t bits : simd::registers) {
                if constexpr (bits >= size * 8) {
                    if (find_chr_in_block<T, FindType, bits, size>(
                        string, c, room, result))
                        return result;
                    break;
                }
            }
        }
        /* Scalar tail: the rest of the room (less than one register) */
        for (; room > 0; --room, ++string) {
            /* The needle (it can be the null-terminator as well) */
            if (*string == c) return string;

            /* The null-terminator: there is no needle in the string */
            if (FindType == OperationType::STRING)
                if (*string == '\0') return nullptr;
        }

        /* We have consumed exactly total bytes */
        if constexpr (!IgnoreSize) size -= total;
    }
}

template <typename T, OperationType FindType, size_t Bits, size_t Size>
requires (
    (
        std::is_same_v<T, const signed char> ||
        std::is_same_v<T, signed char> ||
        std::is_same_v<T, const unsigned char> ||
        std::is_same_v<T, unsigned char>
    ) &&
    (FindType == OperationType::STRING || FindType == OperationType::MEMORY)
)
inline bool find_chr_in_block(
    const T*& ptr, size_t& room, const unsigned char c, const T*& result
) noexcept {
    /* Get the simd wrapper */
    using simd_t = Simd<Bits>;
    using regi_t = simd_t::regi_t;
    using mask_t = simd_t::mask_t;

    /* Less than one register: nothing to do (and nothing to step back into) */
    if (room < Size) return false;

    /* Fill the whole register with the needle */
    const regi_t vc = simd_t::FillWithChar((char)c);

    /* Main loop: whole registers */
    for (; room >= Size; room -= Size, ptr += Size) {
        /* Get the 'find char' register */
        regi_t find_reg;
        if constexpr (FindType == OperationType::MEMORY)
            find_reg = simd_t::CmpeqChar(simd_t::Load(ptr), vc);
        else if constexpr (FindType == OperationType::STRING) {
            const regi_t vs = simd_t::LoadString(ptr);
            find_reg = simd_t::Or(
                simd_t::CmpeqChar(vs, vc),
                simd_t::CmpeqChar(vs, simd_t::ZEROS)
            );
        }

        /* Get the bitmask */
        const Bitmask<mask_t> mask = simd_t::MoveCharMask(find_reg);

        /* There is neither the needle or the null-terminator */
        if (mask.None()) continue;

        /* The stop byte is the needle or the null-terminator.
           In the second case the needle is not in the string */
        const unsigned char* const stop =
            ptr + (size_t)mask.CountZeroesRight();
        if constexpr (FindType == OperationType::MEMORY)
            result = stop;
        else if constexpr (FindType == OperationType::STRING)
            result = *stop == c ? stop : nullptr;
        return true;
    }

    /* The whole room is consumed and nothing was found */
    return false;
}

} // namespace rune::detail
