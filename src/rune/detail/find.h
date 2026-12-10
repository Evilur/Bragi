#pragma once

#include "rune/detail/detail.h"
#include "simd/memory_page.h"
#include "simd/simd.h"

#include <cstddef>

namespace rune::detail {

template <typename T, OperationType FindType, bool IgnoreSize>
requires (
    (
        std::is_same_v<std::remove_const_t<T>, char> ||
        std::is_same_v<std::remove_const_t<T>, signed char> ||
        std::is_same_v<std::remove_const_t<T>, unsigned char>
    ) &&
    (FindType == OperationType::STRING || FindType == OperationType::MEMORY)
)
[[nodiscard]]
T* find_chr(
    const T* ptr, T c, [[maybe_unused]] size_t size = 0
) noexcept;

template <typename T, size_t N, OperationType FindType, bool IgnoreSize>
requires (
    (
        std::is_same_v<std::remove_const_t<T>, char> ||
        std::is_same_v<std::remove_const_t<T>, signed char> ||
        std::is_same_v<std::remove_const_t<T>, unsigned char>
    ) &&
    (FindType == OperationType::STRING || FindType == OperationType::MEMORY)
)
T* find_brk(
    const T* ptr, const T (&brk)[N], [[maybe_unused]] size_t size = 0
) noexcept;

template <typename T, OperationType FindType, size_t Bits, size_t Size>
requires (
    (
        std::is_same_v<std::remove_const_t<T>, char> ||
        std::is_same_v<std::remove_const_t<T>, signed char> ||
        std::is_same_v<std::remove_const_t<T>, unsigned char>
    ) &&
    (FindType == OperationType::STRING || FindType == OperationType::MEMORY)
)
[[nodiscard]]
bool find_chr_in_block(
    const T*& ptr, T c, size_t& room, const T*& result
) noexcept;

template <
    typename T, size_t N, OperationType FindType, size_t Bits, size_t Size
> requires (
    (
        std::is_same_v<std::remove_const_t<T>, char> ||
        std::is_same_v<std::remove_const_t<T>, signed char> ||
        std::is_same_v<std::remove_const_t<T>, unsigned char>
    ) &&
    (FindType == OperationType::STRING || FindType == OperationType::MEMORY)
)
[[nodiscard]]
bool find_brk_in_block(
    const T*& ptr, const T (&brk)[N], size_t& room, const T*& result
) noexcept;

/********************/
/** Initializations */
/********************/

template <typename T, OperationType FindType, bool IgnoreSize>
requires (
    (
        std::is_same_v<std::remove_const_t<T>, char> ||
        std::is_same_v<std::remove_const_t<T>, signed char> ||
        std::is_same_v<std::remove_const_t<T>, unsigned char>
    ) &&
    (FindType == OperationType::STRING || FindType == OperationType::MEMORY)
)
inline T* find_chr(
    const T* ptr, const T c, [[maybe_unused]] size_t size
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
            room = memory_page::get_room(ptr);
        else
            room = rune::min(memory_page::get_room(ptr), size);
        const size_t total = room;

        /* Try to find the char in blocks using 64-512 bit registers
         * For 8-64 bytes per time */
        [[maybe_unused]] const T* result;
        template for (constexpr size_t reg_size : simd::sizes) {
            template for (constexpr size_t bits : simd::registers) {
                if constexpr (bits >= reg_size * 8) {
                    if (find_chr_in_block<T, FindType, bits, reg_size>(
                        ptr, c, room, result))
                        return result;
                    break;
                }
            }
        }

        /* Scalar tail: the rest of the room (less than one register) */
        for (; room > 0; --room, ++ptr) {
            /* The needle (it can be the null-terminator as well) */
            if (*ptr == c) return ptr;

            /* The null-terminator: there is no needle in the ptr */
            if (FindType == OperationType::STRING)
                if (*ptr == '\0') return nullptr;
        }

        /* We have consumed exactly total bytes */
        if constexpr (!IgnoreSize) size -= total;
    }
}

template <typename T, size_t N, OperationType FindType, bool IgnoreSize>
requires (
    (
        std::is_same_v<std::remove_const_t<T>, char> ||
        std::is_same_v<std::remove_const_t<T>, signed char> ||
        std::is_same_v<std::remove_const_t<T>, unsigned char>
    ) &&
    (FindType == OperationType::STRING || FindType == OperationType::MEMORY)
)
inline T* find_brk(
    const T* ptr, const T (&brk)[N], [[maybe_unused]] size_t size
) noexcept {
    static_assert(FindType != OperationType::MEMORY || !IgnoreSize,
                  "Size required");

    /* The break set is empty */
    if (brk[0] == '\0') return nullptr;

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
            room = memory_page::get_room(ptr);
        else
            room = rune::min(memory_page::get_room(ptr), size);
        const size_t total = room;

        /* Try to find chars in blocks using 64-512 bit registers
         * For 8-64 bytes per time */
        [[maybe_unused]] const T* result;
        template for (constexpr size_t reg_size : simd::sizes) {
            template for (constexpr size_t bits : simd::registers) {
                if constexpr (bits >= reg_size * 8) {
                    if (find_brk_in_block<T, N, FindType, bits, reg_size>(
                        ptr, brk, room, result))
                        return const_cast<T*>(result);
                    break;
                }
            }
        }

        /* Scalar tail: the rest of the room (less than one register) */
        for (; room > 0; --room, ++ptr) {
            const T c = *ptr;

            /* The null-terminator: there is no needle in the ptr */
            if constexpr (FindType == OperationType::STRING)
                if (c == '\0') return nullptr;

            /* Check whether the character belongs to the break set */
            for (size_t i = 0; i < N && brk[i] != '\0'; ++i)
                if (c == brk[i]) return const_cast<T*>(ptr);
        }

        /* We have consumed exactly total bytes */
        if constexpr (!IgnoreSize) size -= total;
    }
}

template <typename T, OperationType FindType, size_t Bits, size_t Size>
requires (
    (
        std::is_same_v<std::remove_const_t<T>, char> ||
        std::is_same_v<std::remove_const_t<T>, signed char> ||
        std::is_same_v<std::remove_const_t<T>, unsigned char>
    ) &&
    (FindType == OperationType::STRING || FindType == OperationType::MEMORY)
)
inline bool find_chr_in_block(
    const T*& ptr, const T c, size_t& room, const T*& result
) noexcept {
    /* Get the SIMD wrapper and its register types */
    using simd_t = Simd<Bits>;
    using regi_t = simd_t::regi_t;
    using mask_t = simd_t::mask_t;

    /* Do not read incomplete blocks.
     * The caller will process the remaining bytes using the
     * scalar implementation. */
    if (room < Size) return false;

    /* Get the whole register of the needle */
    const regi_t vc = simd_t::FillWithChar((char)c);

    /* Main SIMD loop.
     * Every iteration processes exactly Size bytes.
     * Since room is limited by the caller to the current memory page,
     * the load never crosses a page boundary. */
    for (; room >= Size; room -= Size, ptr += Size) {
        /* Get the 'find char' register */
        regi_t find_reg;
        if constexpr (FindType == OperationType::MEMORY)
            find_reg = simd_t::CmpeqChar(simd_t::Load((const regi_t*)ptr), vc);
        else if constexpr (FindType == OperationType::STRING) {
            const regi_t vs = simd_t::LoadString((const regi_t*)ptr);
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
           In the second case the needle is not in the buffer */
        const T* const needle_ptr = ptr + mask.CountZeroesRight();
        if constexpr (FindType == OperationType::MEMORY)
            result = needle_ptr;
        else if constexpr (FindType == OperationType::STRING)
            result = *needle_ptr == c ? needle_ptr : nullptr;
        return true;
    }

    /* The whole room is consumed and nothing was found */
    return false;
}

template <
    typename T, size_t N, OperationType FindType, size_t Bits, size_t Size
> requires (
    (
        std::is_same_v<std::remove_const_t<T>, char> ||
        std::is_same_v<std::remove_const_t<T>, signed char> ||
        std::is_same_v<std::remove_const_t<T>, unsigned char>
    ) &&
    (FindType == OperationType::STRING || FindType == OperationType::MEMORY)
)
inline bool find_brk_in_block(
    const T*& ptr, const T (&brk)[N], size_t& room, const T*& result
) noexcept {
    /* Get the SIMD wrapper and its register types */
    using simd_t = Simd<Bits>;
    using regi_t = simd_t::regi_t;
    using mask_t = simd_t::mask_t;

    /* Do not read incomplete blocks.
     * The caller will process the remaining bytes using the
     * scalar implementation. */
    if (room < Size) return false;

    /* Main SIMD loop.
     * Every iteration processes exactly Size bytes.
     * Since room is limited by the caller to the current memory page,
     * the load never crosses a page boundary. */
    for (; room >= Size; room -= Size, ptr += Size) {
        /* Get the source register */
        regi_t vs;
        if constexpr (FindType == OperationType::MEMORY)
            vs = simd_t::Load((const regi_t*)ptr);
        else if constexpr (FindType == OperationType::STRING)
            vs = simd_t::LoadString((const regi_t*)ptr);

        /* Initialize the 'find break character' register */
        regi_t find_reg = simd_t::ZEROS;

        /* The null-terminator is also a stop character for strings */
        if constexpr (FindType == OperationType::STRING)
            find_reg = simd_t::CmpeqChar(vs, simd_t::ZEROS);

        /* Compare the source register against every character
         * in the break set and combine all comparison masks */
        for (size_t i = 0; i < N && brk[i] != '\0'; ++i) {
            const regi_t vc = simd_t::FillWithChar((char)brk[i]);
            find_reg = simd_t::Or(
                find_reg,
                simd_t::CmpeqChar(vs, vc)
            );
        }

        /* Get the bitmask */
        const Bitmask<mask_t> mask = simd_t::MoveCharMask(find_reg);

        /* There is neither a break character nor the null-terminator */
        if (mask.None()) continue;

        /* The stop byte is a break character or the null-terminator.
           In the second case the needle is not in the buffer */
        const T* const needle_ptr = ptr + mask.CountZeroesRight();

        if constexpr (FindType == OperationType::MEMORY)
            result = needle_ptr;
        else if constexpr (FindType == OperationType::STRING)
            result = *needle_ptr == '\0' ? nullptr : needle_ptr;

        return true;
    }

    /* The whole room is consumed and nothing was found */
    return false;
}

} // namespace rune::detail
