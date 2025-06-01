#include <catch2/catch_all.hpp>
#include "../src/time_of_day.hpp"
#include <stdexcept>

TEST_CASE("TimeOfDay construction from valid ticks", "[TimeOfDay]") {
    TimeOfDay t(working_hours_start);
    REQUIRE(t.get_time_in_ticks() == working_hours_start);

    TimeOfDay t2(working_hours_end);
    REQUIRE(t2.get_time_in_ticks() == working_hours_end);
}

TEST_CASE("TimeOfDay construction from invalid ticks throws", "[TimeOfDay]") {
    REQUIRE_THROWS_AS(TimeOfDay(working_hours_start - 1), std::invalid_argument);
    REQUIRE_THROWS_AS(TimeOfDay(working_hours_end + 1), std::invalid_argument);
}

TEST_CASE("TimeOfDay set_time with valid ticks", "[TimeOfDay]") {
    TimeOfDay t(working_hours_start);
    t.set_time(working_hours_end);
    REQUIRE(t.get_time_in_ticks() == working_hours_end);
}

TEST_CASE("TimeOfDay set_time with invalid ticks throws", "[TimeOfDay]") {
    TimeOfDay t(working_hours_start);
    REQUIRE_THROWS_AS(t.set_time(working_hours_start - 1), std::invalid_argument);
    REQUIRE_THROWS_AS(t.set_time(working_hours_end + 1), std::invalid_argument);
}

TEST_CASE("TimeOfDay to_string returns correct format", "[TimeOfDay]") {
    TimeOfDay t(working_hours_start);
    REQUIRE(t.to_string() == Time(working_hours_start).to_string());

    TimeOfDay t2(working_hours_end);
    REQUIRE(t2.to_string() == Time(working_hours_end).to_string());
}
