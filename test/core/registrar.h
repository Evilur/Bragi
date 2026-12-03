#pragma once

#include "core/group.h"

namespace test::detail {

struct Registrar {
    Registrar(Group& group, TestCase& test) noexcept;
};

inline Registrar::Registrar(Group& group, TestCase& test)
noexcept { group.PushTest(test); }

} // namespace test::detail
