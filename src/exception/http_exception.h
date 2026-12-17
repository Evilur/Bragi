#pragma once

#include "exception/exception.h"

class HttpException final : public Exception {
public:
    using Exception::Exception;
};
