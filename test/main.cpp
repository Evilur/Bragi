#include "core/test.h"

#include <cstdint>
#include <new>
#include <stdexcept>

TEST(Math, Equal) {
    CHECK_EQ(1 + 2, 4);
}
TEST(Math, LessThan) {
    CHECK_NEAR(1.1, 1.2, 0.01);
}
TEST(Math, GreaterThan) {
    CHECK_NOTHROW(throw std::runtime_error("PENIS"));
}
TEST(Math, NotEqual) {
    CHECK_THROWS(1 + 1);
}
TEST(Math, GreaterOrEqual) {
    CHECK_THROWS_AS(throw std::bad_alloc(), std::bad_alloc);
}
TEST(Math, LessOrEqual) {
    CONSTEVAL_REQUIRE_EQ(1, 1);
}

int32_t main(const int32_t argc, const char* const argv[]) {
    return test::run(argc, argv);
}
