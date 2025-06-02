#include <catch2/catch_all.hpp>
#include <catch2/catch_test_macros.hpp>
#include "../src/lifeguard.hpp"
#include <stdexcept>
#include <string>
#include <utility>

TEST_CASE("Lifeguard client intervention", "[Lifeguard]")
{
    Client client("John", "Doe", false, "beginner");
    Lifeguard lg("Alice", 1500);

    REQUIRE(lg.get_intervention_client() == nullptr);

    lg.set_intervention_client(&client);
    REQUIRE(lg.get_intervention_client() == &client);

    Time service_time(6); // 30 minutes (6 * 5 minutes (tick))
    lg.start_intervention(&client, service_time);
    REQUIRE(lg.get_intervention_client() == &client);
    REQUIRE(lg.get_intervention_time_left().get_time_in_ticks() == service_time.get_time_in_ticks());

    lg.finish_intervention();
    REQUIRE(lg.get_intervention_client() == nullptr);
    REQUIRE(lg.get_intervention_time_left().get_time_in_ticks() == Time(0).get_time_in_ticks());
}

TEST_CASE("Lifeguard constructor and getters", "[Lifeguard]")
{
    Lifeguard lg("Alice", 1500);

    REQUIRE(lg.get_name() == "Alice");
    REQUIRE(lg.get_hourly_rate_cents() == 1500);
    REQUIRE(lg.get_working_hours().first.get_hours() == 0);
    REQUIRE(lg.get_working_hours().first.get_minutes() == 0);
    REQUIRE(lg.get_working_hours().second.get_hours() == 0);
    REQUIRE(lg.get_working_hours().second.get_minutes() == 0);
    REQUIRE(lg.is_busy() == false);
}

TEST_CASE("Lifeguard setters and getters", "[Lifeguard]")
{
    Lifeguard lg("Bob", 2000);

    lg.set_name("Charlie");
    REQUIRE(lg.get_name() == "Charlie");

    lg.set_hourly_rate_cents(2500);
    REQUIRE(lg.get_hourly_rate_cents() == 2500);

    lg.set_working_hours("08:00", "16:00");
    REQUIRE(lg.get_working_hours().first.get_hours() == 8);
    REQUIRE(lg.get_working_hours().first.get_minutes() == 0);
    REQUIRE(lg.get_working_hours().second.get_hours() == 16);
    REQUIRE(lg.get_working_hours().second.get_minutes() == 0);
}

TEST_CASE("Attraction add/remove", "[Lifeguard]")
{
    Lifeguard lg("Bob", 2000);

    Attraction attr1("Attraction 1", 5);
    Attraction attr2("Attraction 2", 10);
    Attraction attr3("Attraction 3", 15);

    REQUIRE(!lg.is_guarding_attraction(&attr1));
    REQUIRE(!lg.is_guarding_attraction(&attr2));
    REQUIRE(!lg.is_guarding_attraction(&attr3));

    lg.add_guarded_attraction(&attr1);
    lg.add_guarded_attraction(&attr2);
    REQUIRE( lg.is_guarding_attraction(&attr1));
    REQUIRE( lg.is_guarding_attraction(&attr2));
    REQUIRE(!lg.is_guarding_attraction(&attr3));

    lg.remove_guarded_attraction(&attr2);
    REQUIRE( lg.is_guarding_attraction(&attr1));
    REQUIRE(!lg.is_guarding_attraction(&attr2));
    REQUIRE(!lg.is_guarding_attraction(&attr3));

    REQUIRE_THROWS_AS(lg.add_guarded_attraction(&attr1), std::runtime_error);
    REQUIRE_THROWS_AS(lg.remove_guarded_attraction(&attr3), std::runtime_error);
}

TEST_CASE("Lifeguard busy state transitions", "[Lifeguard]")
{
    Lifeguard lg("David", 1800);

    REQUIRE(lg.is_busy() == false);

    lg.make_busy();
    REQUIRE(lg.is_busy() == true);

    lg.make_free();
    REQUIRE(lg.is_busy() == false);
}

TEST_CASE("to_string function returns expected string", "[Lifeguard]")
{
    Lifeguard lg("Eve", 2200);
    lg.set_working_hours("09:00", "17:00");
    lg.make_busy();

    std::string str = lg.to_string();

    REQUIRE(str.find("Eve") != std::string::npos);
    REQUIRE(str.find("22.00") != std::string::npos);
    REQUIRE(str.find("9") != std::string::npos);
    REQUIRE(str.find("17") != std::string::npos);
    REQUIRE(str.find("busy") != std::string::npos);
}

TEST_CASE("Setters with edge values", "[Lifeguard]")
{
    Lifeguard lg("TestLifeguard", 1000);

    lg.set_name("");
    REQUIRE(lg.get_name() == "");

    lg.set_hourly_rate_cents(0);
    REQUIRE(lg.get_hourly_rate_cents() == 0);

    lg.set_working_hours("00:00", "00:00");
    REQUIRE(lg.get_working_hours().first.get_hours() == 0);
    REQUIRE(lg.get_working_hours().first.get_minutes() == 0);
    REQUIRE(lg.get_working_hours().second.get_hours() == 0);
    REQUIRE(lg.get_working_hours().second.get_minutes() == 0);

    lg.set_working_hours("23:00", "23:00");
    REQUIRE(lg.get_working_hours().first.get_hours() == 23);
    REQUIRE(lg.get_working_hours().first.get_minutes() == 0);
    REQUIRE(lg.get_working_hours().second.get_hours() == 23);
    REQUIRE(lg.get_working_hours().second.get_minutes() == 0);
}

TEST_CASE("Multiple setter calls", "[Lifeguard]")
{
    Lifeguard lg("Initial", 1000);

    lg.set_name("First");
    REQUIRE(lg.get_name() == "First");

    lg.set_name("Second");
    REQUIRE(lg.get_name() == "Second");

    lg.set_hourly_rate_cents(1500);
    REQUIRE(lg.get_hourly_rate_cents() == 1500);

    lg.set_hourly_rate_cents(2000);
    REQUIRE(lg.get_hourly_rate_cents() == 2000);

    lg.set_working_hours("08:00", "16:00");
    REQUIRE(lg.get_working_hours().first.get_hours() == 8);
    REQUIRE(lg.get_working_hours().first.get_minutes() == 0);
    REQUIRE(lg.get_working_hours().second.get_hours() == 16);
    REQUIRE(lg.get_working_hours().second.get_minutes() == 0);

    lg.set_working_hours("12:00", "20:00");
    REQUIRE(lg.get_working_hours().first.get_hours() == 12);
    REQUIRE(lg.get_working_hours().first.get_minutes() == 0);
    REQUIRE(lg.get_working_hours().second.get_hours() == 20);
    REQUIRE(lg.get_working_hours().second.get_minutes() == 0);
}
