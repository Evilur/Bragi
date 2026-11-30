#pragma once

#include "exception/exception.h"

class TimeException final : public Exception {
public:
    EXCEPTION_COMMON_CONTSTRUCT(TimeException);
};
