#pragma once

#include <type_traits>

namespace rune {

template <typename T>
constexpr T&& forward(std::remove_reference_t<T>& arg) noexcept;

template <typename T>
constexpr T&& forward(std::remove_reference_t<T>&& arg) noexcept;

/********************/
/** Initializations */
/********************/

template <typename T>
constexpr T&& forward(std::remove_reference_t<T>& arg)
noexcept { return (T&&)arg; }

template <typename T>
constexpr T&& forward(std::remove_reference_t<T>&& arg) noexcept {
    static_assert(
        !std::is_lvalue_reference_v<T>,
        "Cannot forward an rvalue as an lvalue"
    );
    return (T&&)arg;
}

} // namespace rune
