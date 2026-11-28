#pragma once

#include "exception/exception.h"

class TimeException final : public Exception {
public:
    EXCEPTION_COMMON_CONTSTRUCT(TimeException);

    [[nodiscard]]
    const char* what() const noexcept override;
};

inline const char* TimeException::what() const
noexcept { return "Time occured the exception"; }
