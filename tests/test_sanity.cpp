#include <catch2/catch_test_macros.hpp>

TEST_CASE("C++20 project configuration is active")
{
    constexpr int project_standard = __cplusplus;
    REQUIRE(project_standard >= 202002L);
}
