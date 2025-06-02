#include <catch2/catch_all.hpp>
#include "../src/attraction.hpp"
#include <string>
#include <utility>
#include <vector>
#include <queue>

TEST_CASE("Attraction constructor and getters", "[Attraction]")
{
    Attraction attr("Jaccuzi", 50);

    REQUIRE(attr.get_name() == "Jaccuzi");
    REQUIRE(attr.get_capacity() == 50);
    REQUIRE(attr.get_current_clients().empty());
    REQUIRE(attr.get_queued_clients().empty());
    REQUIRE(attr.get_working_hours().first.get_hours() == 0);
    REQUIRE(attr.get_working_hours().second.get_hours() == 0);
}

TEST_CASE("Attraction setters and getters", "[Attraction]")
{
    Attraction attr("Jaccuzi", 30);

    attr.set_name("Slide");
    REQUIRE(attr.get_name() == "Slide");

    attr.set_capacity(100);
    REQUIRE(attr.get_capacity() == 100);

    attr.set_working_hours("09:00", "21:00");
    REQUIRE(attr.get_working_hours().first.get_hours() == 9);
    REQUIRE(attr.get_working_hours().second.get_hours() == 21);
}

TEST_CASE("Attraction current_clients and queued_clients remain empty", "[Attraction]")
{
    Attraction attr("Slide", 20);

    const std::vector<const Client*>& current = attr.get_current_clients();
    const std::queue<const Client*>& queued = attr.get_queued_clients();

    REQUIRE(current.empty());
    REQUIRE(queued.empty());
}

TEST_CASE("to_string function returns expected string", "[Attraction]")
{
    Attraction attr("Slide", 40);
    attr.set_working_hours("10:00", "22:00");

    std::string str = attr.to_string();

    REQUIRE(str.find("Slide") != std::string::npos);
    REQUIRE(str.find("40") != std::string::npos);
    REQUIRE(str.find("10") != std::string::npos);
    REQUIRE(str.find("22") != std::string::npos);
}

TEST_CASE("Setters with edge values", "[Attraction]")
{
    Attraction attr("TestAttraction", 10);

    attr.set_name("");
    REQUIRE(attr.get_name() == "");

    attr.set_capacity(0);
    REQUIRE(attr.get_capacity() == 0);

    attr.set_working_hours("00:00", "00:00");
    REQUIRE(attr.get_working_hours().first.get_hours() == 0);
    REQUIRE(attr.get_working_hours().second.get_hours() == 0);

    attr.set_working_hours("23:00", "23:00");
    REQUIRE(attr.get_working_hours().first.get_hours() == 23);
    REQUIRE(attr.get_working_hours().second.get_hours() == 23);
}

TEST_CASE("Multiple setter calls", "[Attraction]")
{
    Attraction attr("Initial", 1);

    attr.set_name("First");
    REQUIRE(attr.get_name() == "First");

    attr.set_name("Second");
    REQUIRE(attr.get_name() == "Second");

    attr.set_capacity(5);
    REQUIRE(attr.get_capacity() == 5);

    attr.set_capacity(10);
    REQUIRE(attr.get_capacity() == 10);

    attr.set_working_hours("08:00", "16:00");
    REQUIRE(attr.get_working_hours().first.get_hours() == 8);
    REQUIRE(attr.get_working_hours().second.get_hours() == 16);

    attr.set_working_hours("12:00", "20:00");
    REQUIRE(attr.get_working_hours().first.get_hours() == 12);
    REQUIRE(attr.get_working_hours().second.get_hours() == 20);
}
