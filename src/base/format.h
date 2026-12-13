#pragma once

#include "base/detail/format.h"

namespace base {

template <detail::StaticFormatter Formatter, typename... Args>
void printf(Args... args) noexcept;

/********************/
/** Initializations */
/********************/

template <detail::StaticFormatter Formatter, typename... Args>
inline void printf(Args... args) noexcept {
    Formatter.Print(args...);
}

} // namespace base
