#include <catch2/catch_all.hpp>
#include <catch2/catch_test_macros.hpp>
#include "../src/instructor.hpp"
#include "../src/client.hpp"
#include <string>
#include <utility>

TEST_CASE("Instructor constructor and getters", "[Instructor]")
{
    Instructor inst("Alice", 1500, 5);

    REQUIRE(inst.get_name() == "Alice");
    REQUIRE(inst.get_hourly_rate_cents() == 1500);
    REQUIRE(inst.get_max_instructed_clients() == 5);
    REQUIRE(inst.get_working_hours().first.get_hours() == 0);
    REQUIRE(inst.get_working_hours().first.get_minutes() == 0);
    REQUIRE(inst.get_working_hours().second.get_hours() == 0);
    REQUIRE(inst.get_working_hours().second.get_minutes() == 0);
    REQUIRE(inst.is_busy() == false);
}

TEST_CASE("Instructor client management", "[Instructor]")
{
    Instructor inst("Test Instructor", 1000, 2);
    Client client1("Client1", "Last1", false, "beginner");
    Client client2("Client2", "Last2", false, "beginner");
    Client client3("Client3", "Last3", false, "beginner");

    REQUIRE(inst.get_instructed_clients().empty());

    inst.add_client(&client1);
    REQUIRE(inst.has_client(&client1) == true);
    REQUIRE(inst.get_instructed_clients().size() == 1);

    inst.add_client(&client2);
    REQUIRE(inst.has_client(&client2) == true);
    REQUIRE(inst.get_instructed_clients().size() == 2);

    REQUIRE_THROWS_AS(inst.add_client(&client3), std::runtime_error);

    inst.remove_client(&client1);
    REQUIRE(inst.has_client(&client1) == false);
    REQUIRE(inst.get_instructed_clients().size() == 1);

    REQUIRE_THROWS_AS(inst.remove_client(&client1), std::runtime_error);
}

TEST_CASE("Instructor setters and getters", "[Instructor]")
{
    Instructor inst("Bob", 2000, 5);

    inst.set_name("Charlie");
    REQUIRE(inst.get_name() == "Charlie");

    inst.set_hourly_rate_cents(2500);
    REQUIRE(inst.get_hourly_rate_cents() == 2500);

    inst.set_working_hours("08:00", "16:00");
    REQUIRE(inst.get_working_hours().first.get_hours() == 8);
    REQUIRE(inst.get_working_hours().first.get_minutes() == 0);
    REQUIRE(inst.get_working_hours().second.get_hours() == 16);
    REQUIRE(inst.get_working_hours().second.get_minutes() == 0);
}

TEST_CASE("Instructor busy state transitions", "[Instructor]")
{
    Instructor inst("David", 1800, 5);

    REQUIRE(inst.is_busy() == false);

    inst.make_busy();
    REQUIRE(inst.is_busy() == true);

    inst.make_free();
    REQUIRE(inst.is_busy() == false);
}

TEST_CASE("to_string function returns expected string", "[Instructor]")
{
    Instructor inst("Eve", 2200, 5);
    inst.set_working_hours("09:00", "17:00");
    inst.make_busy();

    std::string str = inst.to_string();

    REQUIRE(str.find("Eve") != std::string::npos);
    REQUIRE(str.find("5") != std::string::npos);
    REQUIRE(str.find("22.00") != std::string::npos);
    REQUIRE(str.find("9") != std::string::npos);
    REQUIRE(str.find("17") != std::string::npos);
    REQUIRE(str.find("busy") != std::string::npos);
}

TEST_CASE("Setters with edge values", "[Instructor]")
{
    Instructor inst("TestInstructor", 1000, 5);

    inst.set_name("");
    REQUIRE(inst.get_name() == "");

    inst.set_hourly_rate_cents(0);
    REQUIRE(inst.get_hourly_rate_cents() == 0);

    inst.set_working_hours("00:00", "00:00");
    REQUIRE(inst.get_working_hours().first.get_hours() == 0);
    REQUIRE(inst.get_working_hours().first.get_minutes() == 0);
    REQUIRE(inst.get_working_hours().second.get_hours() == 0);
    REQUIRE(inst.get_working_hours().second.get_minutes() == 0);

    inst.set_working_hours("23:00", "23:00");
    REQUIRE(inst.get_working_hours().first.get_hours() == 23);
    REQUIRE(inst.get_working_hours().first.get_minutes() == 0);
    REQUIRE(inst.get_working_hours().second.get_hours() == 23);
    REQUIRE(inst.get_working_hours().second.get_minutes() == 0);
}

TEST_CASE("Multiple setter calls", "[Instructor]")
{
    Instructor inst("Initial", 1000, 5);

    inst.set_name("First");
    REQUIRE(inst.get_name() == "First");

    inst.set_name("Second");
    REQUIRE(inst.get_name() == "Second");

    inst.set_hourly_rate_cents(1500);
    REQUIRE(inst.get_hourly_rate_cents() == 1500);

    inst.set_hourly_rate_cents(2000);
    REQUIRE(inst.get_hourly_rate_cents() == 2000);

    inst.set_working_hours("08:00", "16:00");
    REQUIRE(inst.get_working_hours().first.get_hours() == 8);
    REQUIRE(inst.get_working_hours().first.get_minutes() == 0);
    REQUIRE(inst.get_working_hours().second.get_hours() == 16);
    REQUIRE(inst.get_working_hours().second.get_minutes() == 0);

    inst.set_working_hours("12:00", "20:00");
    REQUIRE(inst.get_working_hours().first.get_hours() == 12);
    REQUIRE(inst.get_working_hours().first.get_minutes() == 0);
    REQUIRE(inst.get_working_hours().second.get_hours() == 20);
    REQUIRE(inst.get_working_hours().second.get_minutes() == 0);
}
