#pragma once

#include <concepts>
#include <type_traits>

template <typename T>
concept is_char_type =
    std::same_as<std::remove_cv_t<T>, char> ||
    std::same_as<std::remove_cv_t<T>, signed char> ||
    std::same_as<std::remove_cv_t<T>, unsigned char>;
