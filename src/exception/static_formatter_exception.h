#pragma once

#include "exception/exception.h"

class StaticFormatterException final : public Exception {
public:
    using Exception::Exception;
};
