#pragma once

#include "exception/exception.h"

class StaticFormatException final : public Exception {
public:
    using Exception::Exception;
};
