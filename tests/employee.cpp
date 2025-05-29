#include <catch2/catch_all.hpp>
#include <catch2/catch_test_macros.hpp>
#include "../src/employee.hpp"
#include <string>
#include <utility>

// FIXME Employee will be abstract, change the tests to use child classes for tests

TEST_CASE("Employee constructor and getters", "[Employee]")
{
    Employee emp("Alice", 1500);

    REQUIRE(emp.get_name() == "Alice");
    REQUIRE(emp.get_hourly_rate_cents() == 1500);
    REQUIRE(emp.get_working_hours().first.get_hours() == 0);
    REQUIRE(emp.get_working_hours().first.get_minutes() == 0);
    REQUIRE(emp.get_working_hours().second.get_hours() == 0);
    REQUIRE(emp.get_working_hours().second.get_minutes() == 0);
    REQUIRE(emp.is_busy() == false);
}

TEST_CASE("Employee setters and getters", "[Employee]")
{
    Employee emp("Bob", 2000);

    emp.set_name("Charlie");
    REQUIRE(emp.get_name() == "Charlie");

    emp.set_hourly_rate_cents(2500);
    REQUIRE(emp.get_hourly_rate_cents() == 2500);

    emp.set_working_hours("08:00", "16:00");
    REQUIRE(emp.get_working_hours().first.get_hours() == 8);
    REQUIRE(emp.get_working_hours().first.get_minutes() == 0);
    REQUIRE(emp.get_working_hours().second.get_hours() == 16);
    REQUIRE(emp.get_working_hours().second.get_minutes() == 0);
}

TEST_CASE("Employee busy state transitions", "[Employee]")
{
    Employee emp("David", 1800);

    REQUIRE(emp.is_busy() == false);

    emp.make_busy();
    REQUIRE(emp.is_busy() == true);

    emp.make_free();
    REQUIRE(emp.is_busy() == false);
}

TEST_CASE("to_string function returns expected string", "[Employee]")
{
    Employee emp("Eve", 2200);
    emp.set_working_hours("09:00", "17:00");
    emp.make_busy();

    std::string str = emp.to_string();

    REQUIRE(str.find("Eve") != std::string::npos);
    REQUIRE(str.find("22.00") != std::string::npos);
    REQUIRE(str.find("9") != std::string::npos);
    REQUIRE(str.find("17") != std::string::npos);
    REQUIRE(str.find("busy") != std::string::npos);
}

TEST_CASE("Setters with edge values", "[Employee]")
{
    Employee emp("TestEmployee", 1000);

    emp.set_name("");
    REQUIRE(emp.get_name() == "");

    emp.set_hourly_rate_cents(0);
    REQUIRE(emp.get_hourly_rate_cents() == 0);

    emp.set_working_hours("00:00", "00:00");
    REQUIRE(emp.get_working_hours().first.get_hours() == 0);
    REQUIRE(emp.get_working_hours().first.get_minutes() == 0);
    REQUIRE(emp.get_working_hours().second.get_hours() == 0);
    REQUIRE(emp.get_working_hours().second.get_minutes() == 0);

    emp.set_working_hours("23:00", "23:00");
    REQUIRE(emp.get_working_hours().first.get_hours() == 23);
    REQUIRE(emp.get_working_hours().first.get_minutes() == 0);
    REQUIRE(emp.get_working_hours().second.get_hours() == 23);
    REQUIRE(emp.get_working_hours().second.get_minutes() == 0);
}

TEST_CASE("Multiple setter calls", "[Employee]")
{
    Employee emp("Initial", 1000);

    emp.set_name("First");
    REQUIRE(emp.get_name() == "First");

    emp.set_name("Second");
    REQUIRE(emp.get_name() == "Second");

    emp.set_hourly_rate_cents(1500);
    REQUIRE(emp.get_hourly_rate_cents() == 1500);

    emp.set_hourly_rate_cents(2000);
    REQUIRE(emp.get_hourly_rate_cents() == 2000);

    emp.set_working_hours("08:00", "16:00");
    REQUIRE(emp.get_working_hours().first.get_hours() == 8);
    REQUIRE(emp.get_working_hours().first.get_minutes() == 0);
    REQUIRE(emp.get_working_hours().second.get_hours() == 16);
    REQUIRE(emp.get_working_hours().second.get_minutes() == 0);

    emp.set_working_hours("12:00", "20:00");
    REQUIRE(emp.get_working_hours().first.get_hours() == 12);
    REQUIRE(emp.get_working_hours().first.get_minutes() == 0);
    REQUIRE(emp.get_working_hours().second.get_hours() == 20);
    REQUIRE(emp.get_working_hours().second.get_minutes() == 0);
}
