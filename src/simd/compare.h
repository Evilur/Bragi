#pragma once

#include "simd/detail.h"
#include "rune/char.h"
#include "type/bitmask.h"

namespace simd {

[[nodiscard]]
int32_t strcmp(const char* x1, const char* x2) noexcept;

[[nodiscard]]
int32_t strncmp(const char* x1, const char* x2, size_t len) noexcept;

[[nodiscard]]
bool streq(const char* x1, const char* x2) noexcept;

[[nodiscard]]
bool strneq(const char* x1, const char* x2, size_t len) noexcept;

[[nodiscard]]
int32_t strcasecmp(const char* x1, const char* x2) noexcept;

[[nodiscard]]
int32_t strncasecmp(const char* x1, const char* x2, size_t len) noexcept;

[[nodiscard]]
bool strcaseeq(const char* x1, const char* x2) noexcept;

[[nodiscard]]
bool strncaseeq(const char* x1, const char* x2, size_t len) noexcept;

[[nodiscard]]
int32_t memcmp(const void* x1, const void* x2, size_t size) noexcept;

[[nodiscard]]
bool memeq(const void* x1, const void* x2, size_t size) noexcept;

namespace detail::compare {

template <typename T, OperationType CompareType, bool IgnoreSize>
[[nodiscard]]
T compare(
        const unsigned char* x1, const unsigned char* x2,
        [[maybe_unused]] size_t size = 0
) noexcept;

template <typename T, size_t Bits, size_t Size, OperationType CompareType>
requires SimdBackendLike<SimdBackend<Bits>>
[[nodiscard]]
bool compare_blocks(
        const unsigned char*& x1, const unsigned char*& x2,
        size_t& room, T& result
) noexcept;

} // namespace detail::compare

/********************/
/** Initializations */
/********************/

inline int32_t strcmp(const char* const x1, const char* const x2) noexcept {
    return detail::compare::compare<
        int32_t, detail::OperationType::STR, true>
    ((const unsigned char*)x1, (const unsigned char*)x2);
}

inline int32_t strncmp(
    const char* const x1, const char* const x2,
    const size_t len
) noexcept {
    return detail::compare::compare<
        int32_t, detail::OperationType::STR, false
    >((const unsigned char*)x1, (const unsigned char*)x2, len);
}

inline bool streq(const char* const x1, const char* const x2) noexcept {
    return detail::compare::compare<
        bool, detail::OperationType::STR, true>
    ((const unsigned char*)x1, (const unsigned char*)x2);
}

inline bool strneq(
    const char* const x1, const char* const x2,
    const size_t len
) noexcept {
    return detail::compare::compare<
        bool, detail::OperationType::STR, false
    >((const unsigned char*)x1, (const unsigned char*)x2, len);
}

inline int32_t strcasecmp(
    const char* const x1, const char* const x2
) noexcept {
    return detail::compare::compare<
        int32_t, detail::OperationType::STRCASE, true
    >((const unsigned char*)x1, (const unsigned char*)x2);
}

inline int32_t strncasecmp(
    const char* const x1, const char* const x2,
    const size_t len
) noexcept {
    return detail::compare::compare<
        int32_t, detail::OperationType::STRCASE, false
    >((const unsigned char*)x1, (const unsigned char*)x2, len);
}

inline bool strcaseeq(const char* const x1, const char* const x2) noexcept {
    return detail::compare::compare<
        bool, detail::OperationType::STRCASE, true>
    ((const unsigned char*)x1, (const unsigned char*)x2);
}

inline bool strncaseeq(
    const char* const x1, const char* const x2,
    const size_t len
) noexcept {
    return detail::compare::compare<
        bool, detail::OperationType::STRCASE, false
    >((const unsigned char*)x1, (const unsigned char*)x2, len);
}

inline int32_t memcmp(
    const void* const x1, const void* const x2, const size_t size
) noexcept {
    return detail::compare::compare<
        int32_t, detail::OperationType::MEM, false
    >((const unsigned char*)x1, (const unsigned char*)x2, size);
}

inline bool memeq(
    const void* const x1, const void* const x2, const size_t size
) noexcept {
    return detail::compare::compare<
        bool, detail::OperationType::MEM, false
    >((const unsigned char*)x1, (const unsigned char*)x2, size);
}

namespace detail::compare {

template <typename T, detail::OperationType CompareType, bool IgnoreSize>
inline T compare(
    const unsigned char* x1, const unsigned char* x2,
    [[maybe_unused]] size_t size
) noexcept {
    static_assert(CompareType != OperationType::MEM || !IgnoreSize,
                  "memcmp needs the size");
    static_assert(std::is_same_v<T, int32_t> || std::is_same_v<T, bool>,
                  "Unsupported T");

    /* Check for the equal pointers */
    if (x1 == x2) {
        if constexpr (std::is_same_v<T, int32_t>)
            return 0;
        else return true;
    }

    /* Try to use the SIMD */
    for (;;) {
        /* Check for the zero size */
        if constexpr (!IgnoreSize) {
            if (size == 0) {
                if constexpr (std::is_same_v<T, int32_t>)
                    return 0;
                else return true;
            }
        }

        /* How many bytes we can safely process in this iteration */
        size_t room;
        if constexpr (CompareType == OperationType::MEM)
            room = size;
        else if constexpr (IgnoreSize)
            room = page_room(x1, x2);
        else
            room = min(page_room(x1, x2), size);
        const size_t total = room;

        [[maybe_unused]] T result;

#       ifdef SUPPORT_256_BIT
        if (compare_blocks<T, 256, 32, CompareType>(x1, x2, room, result))
            return result;
#       endif
#       ifdef SUPPORT_128_BIT
        if (compare_blocks<T, 128, 16, CompareType>(x1, x2, room, result))
            return result;
        if (compare_blocks<T, 128, 8, CompareType>(x1, x2, room, result))
            return result;
        if (compare_blocks<T, 128, 4, CompareType>(x1, x2, room, result))
            return result;
#       endif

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
                        if constexpr (std::is_same_v<T, int32_t>)
                            return (int32_t)c1 - (int32_t)c2;
                        else return false;
                    }
                }

                /* For regular compare */
                else {
                    if constexpr (std::is_same_v<T, int32_t>)
                        return (int32_t)*x1 - (int32_t)*x2;
                    else return false;
                }
            }

            /* Check for the null-terminator */
            if constexpr (CompareType != OperationType::MEM) {
                if (*x1 == '\0') {
                    if constexpr (std::is_same_v<T, int32_t>)
                        return 0;
                    else return true;
                }
            }
        }

        /* We have consumed exactly total bytes */
        if constexpr (!IgnoreSize) size -= total;
    }
}

template <
    typename T, size_t Bits, size_t Size, detail::OperationType CompareType
> requires detail::SimdBackendLike<detail::SimdBackend<Bits>>
inline bool compare_blocks(
    const unsigned char*& x1, const unsigned char*& x2,
    size_t& room, T& result
) noexcept {
    /* Get the simd wrapper */
    using simd_t = SimdBackend<Bits>;
    using reg_t = simd_t::reg_t;
    using mask_t = simd_t::mask_t;

    /* Less than one register: nothing to do (and nothing to step back into) */
    if (room < Size) return false;

    /* Compare one register. Returns true if we found the difference
       or the null-terminator (the result is saved in this case) */
    const auto compare = [&result](
        const unsigned char* ptr1,
        const unsigned char* ptr2
    ) noexcept -> bool {
        /* Load the data to the reg */
        reg_t vx1; reg_t vx2;
        if constexpr (CompareType == OperationType::MEM) {
            vx1 = simd_t::load(ptr1);
            vx2 = simd_t::load(ptr2);
        } else {
            vx1 = simd_t::load_string(ptr1);
            vx2 = simd_t::load_string(ptr2);
        }

        /* Save the equal mask here */
        Bitmask<mask_t> mask;
        if constexpr (CompareType == OperationType::STR)
            mask = simd_t::movemask_epi8(
                simd_t::andnot(
                    simd_t::cmpeq_epi8(vx1, simd_t::setzero()),
                    simd_t::cmpeq_epi8(vx1, vx2)
                )
            );
        else if constexpr (CompareType == OperationType::STRCASE)
            mask = simd_t::movemask_epi8(
                simd_t::andnot(
                    simd_t::cmpeq_epi8(vx1, simd_t::setzero()),
                    simd_t::cmpeq_epi8(
                        lower_reg<simd_t>(vx1), lower_reg<simd_t>(vx2)
                    )
                )
            );
        else mask = simd_t::movemask_epi8(simd_t::cmpeq_epi8(vx1, vx2));

        /* All chars are equal and there is no null-terminator */
        if (mask.All()) return false;

        /* Save the difference */
        const size_t index = mask.CountOnesRight();
        if constexpr (CompareType == OperationType::STRCASE)
            result = (int32_t)rune::ascii_to_lower(ptr1[index]) -
                     (int32_t)rune::ascii_to_lower(ptr2[index]);
        else
            result = (int32_t)ptr1[index] -
                     (int32_t)ptr2[index];
        return true;
    };

    /* Main loop: whole registers (the same as it was before) */
    for (; room >= Size; room -= Size, x1 += Size, x2 += Size)
        if (compare(x1, x2)) return true;

    /* The whole room is consumed and nothing was found */
    return false;
}

} // namespace detail::compare

} // namespace simd
