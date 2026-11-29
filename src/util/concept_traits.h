#pragma once

#include <concepts>

template <typename T, typename U>
concept returns = std::same_as<T, U>;
