#pragma once

#include <cstdint>

namespace base::detail {

enum class OperationType : uint8_t { MEMORY, STRING, STRCASE };

} // namespace base::detail
