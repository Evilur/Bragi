#pragma once

namespace rune {

template<typename T>
[[nodiscard]]
constexpr T&& move(T& obj) noexcept;

template<typename T>
constexpr T&& move(T& obj) noexcept { return (T&&)obj; }

} // namespace rune
