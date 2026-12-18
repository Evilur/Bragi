#pragma once

#include "base/forward.h"
#include "util/logger.h"

#include <cassert>
#include <cstddef>
#include <cstdlib>
#include <memory>

namespace base {

template <typename T>
constexpr std::remove_extent_t<T>* malloc() noexcept
requires (!std::is_array_v<T>);
template <typename T>
constexpr std::remove_extent_t<T>* malloc(size_t count) noexcept
requires (std::is_array_v<T>);

template <typename T>
constexpr bool mexpand(
    T* ptr, size_t old_count, size_t new_count
) noexcept;

template <typename T>
constexpr void mshrink(
    T* ptr, size_t old_count, size_t new_count
) noexcept;

template <typename T>
constexpr void free(T* ptr) noexcept
requires (!std::is_array_v<T>);
template <typename T>
constexpr void free(std::remove_extent_t<T>* ptr, size_t count) noexcept
requires (std::is_array_v<T>);

template <typename T>
constexpr void destroy(T* ptr) noexcept
requires (!std::is_array_v<T>);
template <typename T>
constexpr void destroy(std::remove_extent_t<T>* ptr, size_t count) noexcept
requires (std::is_array_v<T>);

template <typename T, typename... Args>
constexpr T* create(Args&&... args) noexcept
requires (!std::is_array_v<T>);

namespace detail { void alloc_abort() noexcept; }

/********************/
/** Initializations */
/********************/

template <typename T>
constexpr std::remove_extent_t<T>* malloc() noexcept
requires (!std::is_array_v<T>) {
    /* Allocate the memory */
    if consteval {
        return std::allocator<T>().allocate(1);
    } else {
        T* const allocated = (T*)::aligned_alloc(sizeof(T), sizeof(T));
        if (allocated == nullptr) detail::alloc_abort();
        return allocated;
    }
}

template <typename T>
constexpr std::remove_extent_t<T>* malloc(const size_t count) noexcept
requires (std::is_array_v<T>) {
    using extentless_t = std::remove_extent_t<T>;

    /* Check for the invalid size */
    assert(count > 0);

    /* Allocate the memory */
    if consteval {
        return std::allocator<extentless_t>().allocate(count);
    } else {
        extentless_t* const allocated = (extentless_t*)::aligned_alloc(
            alignof(extentless_t), sizeof(extentless_t) * count
        );
        if (allocated == nullptr) detail::alloc_abort();
        return allocated;
    }
}

template <typename T>
constexpr bool mexpand(
    T* const ptr, const size_t old_count, const size_t new_count
) noexcept {
    if consteval {
        /* This is impossible in that context */
        return false;
    } else {
        (void)ptr;
        (void)old_count;
        (void)new_count;
        assert(!"Not implemented yet");
    }
}

template <typename T>
constexpr void mshrink(
    T* const ptr, const size_t old_count, const size_t new_count
) noexcept {
    (void)ptr;
    (void)old_count;
    (void)new_count;
    assert(!"Not implemented yet");
}

template <typename T>
constexpr void free(T* ptr) noexcept
requires (!std::is_array_v<T>) {
    if consteval {
        std::allocator<T>().deallocate(ptr, 1);
    } else {
        ::free_aligned_sized(ptr, alignof(T), sizeof(T));
    }
}

template <typename T>
constexpr void free(std::remove_extent_t<T>* ptr, const size_t count) noexcept
requires (std::is_array_v<T>) {
    using extentless_t = std::remove_extent_t<T>;
    if consteval {
        std::allocator<extentless_t>().deallocate(ptr, count);
    } else {
        ::free_aligned_sized(
            ptr, alignof(extentless_t), sizeof(extentless_t) * count
        );
    }
}

template <typename T>
constexpr void destroy(T* const ptr) noexcept
requires (!std::is_array_v<T>) {
    if constexpr (!std::is_trivially_destructible_v<T>)
        ptr->~T();
}

template <typename T>
constexpr void destroy(std::remove_extent_t<T>* const ptr, const size_t count)
noexcept
requires (std::is_array_v<T>) {
    using extentless_t = std::remove_extent_t<T>;
    if constexpr (!std::is_trivially_destructible_v<extentless_t>)
        for (size_t i = 0; i < count; ++i)
            ptr[i].~extentless_t();
}

template <typename T, typename... Args>
constexpr T* create(Args&&... args) noexcept
requires (!std::is_array_v<T>) {
    /* Allocate the memory */
    T* const buffer = base::malloc<T>();

    /* Create the object */
    if consteval {
        return std::construct_at<T>(buffer, base::forward<Args>(args)...);
    } else {
        return ::new (buffer) T(base::forward<Args>(args)...);
    }
}

inline void detail::alloc_abort() noexcept {
    FATAL_LOG("Failed to allocate the memory");
    abort();
}

} // namespace base
