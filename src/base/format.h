#pragma once

#include "base/detail/format.h"

namespace base {

template <detail::StaticFormatter Formatter, typename... Args>
size_t snprintf(char* buffer, size_t buffer_size, Args... args) noexcept;

/********************/
/** Initializations */
/********************/

template <detail::StaticFormatter Formatter, typename... Args>
inline size_t snprintf(
    char* const buffer, const size_t buffer_size, Args... args
) noexcept {
    return Formatter.Print(buffer, buffer_size, args...);
}

} // namespace base
