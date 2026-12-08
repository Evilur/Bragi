#pragma once

#include "util/minmax.h"

#include <cstddef>

#ifdef _WIN32
#  define WIN32_LEAN_AND_MEAN
#  include <windows.h>
#else
#  include <unistd.h>
#endif

namespace memory_page {

[[nodiscard]]
size_t get_room(const void* ptr) noexcept;

[[nodiscard]]
size_t get_room(const void* ptr1, const void* ptr2) noexcept;

[[nodiscard]]
size_t get_page_size() noexcept;

/********************/
/** Initializations */
/********************/

inline const size_t K_PAGE_SIZE = get_page_size();
inline const size_t K_PAGE_MASK = K_PAGE_SIZE - 1;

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

inline size_t get_page_size() noexcept {
#ifdef _WIN32
    SYSTEM_INFO sys_info;
    GetSystemInfo(&sys_info);
    return (size_t)sys_info.dwPageSize;
#else
    const ssize_t res = sysconf(_SC_PAGESIZE);
    return res > 0 ? (size_t)res : 4096;
#endif
}

} // namespace memory_page
