#include "core/test.h"

#include <cstdint>

TEST(String, Compare) { }
TEST(String, Equal) { }
TEST(String, ToInt) { }
TEST(String, ToLower) { }

TEST(Math, Equal) { }
TEST(Math, LessThan) { }
TEST(Math, GreaterThan) { }
TEST(Math, NotEqual) { }
TEST(Math, GreaterOrEqual) { }
TEST(Math, LessOrEqual) { }

int32_t main(const int32_t argc, const char* const argv[]) {
    return test::run(argc, argv);
}
