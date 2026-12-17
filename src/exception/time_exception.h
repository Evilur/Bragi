#pragma once

#include "exception/exception.h"

class TimeException final : public Exception {
public:
    using Exception::Exception;
};
