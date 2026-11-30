#pragma once

#include "exception/exception.h"

class HttpException final : public Exception {
public:
    EXCEPTION_COMMON_CONTSTRUCT(HttpException);
};
