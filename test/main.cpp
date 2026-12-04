#include "core/test.h"
#include "type/string.h"

#include <cstdint>

TEST(String, Compare) {
}
TEST(String, Equal) {
}
TEST(String, ToInt) {
}
TEST(String, ToLower) {
}

TEST(Math, Equal) {
    CHECK_EQ(1 + 2, 4);
    CHECK_NEAR(1.1, 1.2, 0.01);
}
TEST(Math, LessThan) {
}
TEST(Math, GreaterThan) {
}
TEST(Math, NotEqual) {
}
TEST(Math, GreaterOrEqual) {
}
TEST(Math, LessOrEqual) {
}

int32_t main(const int32_t argc, const char* const argv[]) {
    return test::run(argc, argv);
}
