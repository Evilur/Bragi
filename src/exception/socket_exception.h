#pragma once

#include "exception/exception.h"

class SocketException final : public Exception {
public:
    EXCEPTION_COMMON_CONTSTRUCT(SocketException);
};
