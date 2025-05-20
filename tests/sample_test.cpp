#include <catch2/catch_all.hpp>
#include <catch2/catch_test_macros.hpp>

TEST_CASE("Sample Test", "[SampleTag]")
{
    REQUIRE(0 == 0);
}

int main(int argc, char **argv)
{
    return Catch::Session().run(argc, argv);
}
