#pragma once

#include "exception/exception.h"

class SocketException final : public Exception {
public:
    using Exception::Exception;
};
