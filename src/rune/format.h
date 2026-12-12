#pragma once

#include "rune/detail/format.h"

namespace rune {

template <detail::StaticFormatter Formatter, typename... Args>
void printf(Args... args) noexcept;

/********************/
/** Initializations */
/********************/

template <detail::StaticFormatter Formatter, typename... Args>
inline void printf(Args... args) noexcept {
    Formatter.Print(args...);
}

} // namespace rune
