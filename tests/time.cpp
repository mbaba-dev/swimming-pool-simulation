#include <catch2/catch_all.hpp>
#include "../src/time.hpp"
#include <stdexcept>

TEST_CASE("Time construction from valid ticks", "[Time]") {
    Time t(0);
    REQUIRE(t.get_time_in_ticks() == 0);
    REQUIRE(t.get_hours() == 0);
    REQUIRE(t.get_minutes() == 0);

    Time t2(288);
    REQUIRE(t2.get_time_in_ticks() == 288);
    REQUIRE(t2.get_hours() == 24);
    REQUIRE(t2.get_minutes() == 0);
}

TEST_CASE("Time construction from invalid ticks throws", "[Time]") {
    REQUIRE_THROWS_AS(Time(289), std::invalid_argument);
}

TEST_CASE("Time construction from valid string", "[Time]") {
    Time t("00:00");
    REQUIRE(t.get_time_in_ticks() == 0);
    REQUIRE(t.get_hours() == 0);
    REQUIRE(t.get_minutes() == 0);

    Time t2("23:55");
    REQUIRE(t2.get_time_in_ticks() == 287);
    REQUIRE(t2.get_hours() == 23);
    REQUIRE(t2.get_minutes() == 55);
}

TEST_CASE("Time construction from invalid string throws", "[Time]") {
    REQUIRE_THROWS_AS(Time("24:05"), std::invalid_argument);
    REQUIRE_THROWS_AS(Time("12:60"), std::invalid_argument);
    REQUIRE_THROWS_AS(Time("1234"), std::invalid_argument);
    REQUIRE_THROWS_AS(Time("ab:cd"), std::invalid_argument);
    REQUIRE_THROWS_AS(Time("12-34"), std::invalid_argument);
}

TEST_CASE("Set time with valid ticks", "[Time]") {
    Time t(0);
    t.set_time(100);
    REQUIRE(t.get_time_in_ticks() == 100);
    REQUIRE(t.get_hours() == (100 * 5) / 60);
    REQUIRE(t.get_minutes() == (100 * 5) % 60);
}

TEST_CASE("Set time with invalid ticks throws", "[Time]") {
    Time t(0);
    REQUIRE_THROWS_AS(t.set_time(289), std::invalid_argument);
}

TEST_CASE("Set time with valid string", "[Time]") {
    Time t(0);
    t.set_time("12:30");
    REQUIRE(t.get_hours() == 12);
    REQUIRE(t.get_minutes() == 30);
}

TEST_CASE("Set time with invalid string throws", "[Time]") {
    Time t(0);
    REQUIRE_THROWS_AS(t.set_time("24:05"), std::invalid_argument);
    REQUIRE_THROWS_AS(t.set_time("12:60"), std::invalid_argument);
    REQUIRE_THROWS_AS(t.set_time("1234"), std::invalid_argument);
    REQUIRE_THROWS_AS(t.set_time("ab:cd"), std::invalid_argument);
    REQUIRE_THROWS_AS(t.set_time("12-34"), std::invalid_argument);
}

TEST_CASE("to_string returns correct format", "[Time]") {
    Time t("00:00");
    REQUIRE(t.to_string() == "00:00");

    Time t2("23:55");
    REQUIRE(t2.to_string() == "23:55");

    Time t3(0);
    REQUIRE(t3.to_string() == "00:00");

    Time t4(287);
    REQUIRE(t4.to_string() == "23:55");
}

TEST_CASE("Time post-increment operator increases time by one tick", "[Time][operator++]") {
    Time t("12:00");
    Time t_old = t++;
    REQUIRE(t_old.get_time_in_ticks() == 144); // 12:00 in ticks
    REQUIRE(t.get_time_in_ticks() == 145);     // 12:05 in ticks
}

TEST_CASE("Time equality operator works correctly", "[Time][operator==]") {
    Time t1("08:30");
    Time t2("08:30");
    Time t3("09:00");
    REQUIRE(t1 == t2);
    REQUIRE_FALSE(t1 == t3);
}

TEST_CASE("Time three-way comparison operator works correctly", "[Time][operator<=>]") {
    Time t1("10:00");
    Time t2("10:00");
    Time t3("11:00");
    Time t4("09:00");

    REQUIRE((t1 <=> t2) == 0);
    REQUIRE((t1 <=> t3) < 0);
    REQUIRE((t1 <=> t4) > 0);
}
