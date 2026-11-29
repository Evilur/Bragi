#pragma once

#include <utility>

template <class T1, class T2>
constexpr decltype(auto) min(T1&& x1, T2&& x2) {
    return (x2 < x1) ? std::forward<T2>(x2) : std::forward<T1>(x1);
}

template <class T1, class T2>
constexpr decltype(auto) max(T1&& x1, T2&& x2) {
    return (x1 < x2) ? std::forward<T2>(x2) : std::forward<T1>(x1);
}
