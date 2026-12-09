#pragma once

#include <utility>

namespace rune {

template <typename T1, typename T2>
constexpr decltype(auto) min(T1&& x1, T2&& x2)
{ return (x2 < x1) ? std::forward<T2>(x2) : std::forward<T1>(x1); }

template <typename T1, typename T2>
constexpr decltype(auto) max(T1&& x1, T2&& x2)
{ return (x1 < x2) ? std::forward<T2>(x2) : std::forward<T1>(x1); }

}  // namespace rune
