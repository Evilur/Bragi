#pragma once

#include "util/minmax.h"

#include <cstddef>

namespace memory_page {

inline constexpr size_t K_PAGE_SIZE = 4096;
inline constexpr size_t K_PAGE_MASK = K_PAGE_SIZE - 1;

[[nodiscard]]
size_t get_room(const void* ptr) noexcept;

[[nodiscard]]
size_t get_room(const void* ptr1, const void* ptr2) noexcept;

/********************/
/** Initializations */
/********************/

inline size_t get_room(const void* const ptr)
noexcept { return K_PAGE_SIZE - ((size_t)ptr & K_PAGE_MASK); }

inline size_t get_room(
    const void* const ptr1, const void* const ptr2
) noexcept {
    return (size_t)(K_PAGE_SIZE - max(
        (size_t)ptr1 & K_PAGE_MASK,
        (size_t)ptr2 & K_PAGE_MASK
    ));
}

} // namespace memory_page
