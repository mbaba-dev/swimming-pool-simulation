#include <catch2/catch_all.hpp>
#include <catch2/catch_test_macros.hpp>
#include "../src/cashier.hpp"
#include <string>
#include <utility>
#include "../src/client.hpp"

TEST_CASE("Cashier constructor and getters", "[Cashier]")
{
    Cashier cs("Alice", 1500);

    REQUIRE(cs.get_name() == "Alice");
    REQUIRE(cs.get_hourly_rate_cents() == 1500);
    REQUIRE(cs.get_working_hours().first.get_hours() == 0);
    REQUIRE(cs.get_working_hours().first.get_minutes() == 0);
    REQUIRE(cs.get_working_hours().second.get_hours() == 0);
    REQUIRE(cs.get_working_hours().second.get_minutes() == 0);
    REQUIRE(cs.is_busy() == false);
}

TEST_CASE("generate_receipt produces valid receipts", "[Cashier][generate_receipt]")
{
    Cashier cashier("TestCashier", 1000);
    Time current_time("12:00");

    Client client_no_discount("No", "Discount", false, "beginner");
    Client client_with_discount("With", "Discount", true, "advanced");

    auto receipt1 = cashier.generate_receipt(client_no_discount, current_time);
    auto receipt2 = cashier.generate_receipt(client_with_discount, current_time);

    // Check ticket type is within valid range
    REQUIRE(static_cast<int>(receipt1.get_type()) >= 0);
    REQUIRE(static_cast<int>(receipt1.get_type()) <= 3);
    REQUIRE(static_cast<int>(receipt2.get_type()) >= 0);
    REQUIRE(static_cast<int>(receipt2.get_type()) <= 3);

    // Check for no discount
    REQUIRE(receipt1.get_is_discounted() == false);

    // Check for discount
    REQUIRE(receipt2.get_is_discounted() == true);

    // Check entry time matches
    REQUIRE(receipt1.get_entry_time().to_string() == current_time.to_string());
    REQUIRE(receipt2.get_entry_time().to_string() == current_time.to_string());
}

TEST_CASE("Serve client and get served client", "[Cashier]")
{
    Client client("John", "Doe", false, "beginner");
    Cashier cashier("Alice", 1500);

    cashier.serve_client(&client, Time("00:30"));

    const Client* served_client = cashier.get_served_client();
    REQUIRE(served_client != nullptr);
    REQUIRE(served_client->get_first_name() == "John");
    REQUIRE(served_client->get_last_name() == "Doe");

    std::string cashier_str = cashier.to_string();
    REQUIRE(cashier_str.find("John") != std::string::npos);
    REQUIRE(cashier_str.find("Doe") != std::string::npos);
}

TEST_CASE("Cashier setters and getters", "[Cashier]")
{
    Cashier cs("Bob", 2000);

    cs.set_name("Charlie");
    REQUIRE(cs.get_name() == "Charlie");

    cs.set_hourly_rate_cents(2500);
    REQUIRE(cs.get_hourly_rate_cents() == 2500);

    cs.set_working_hours("08:00", "16:00");
    REQUIRE(cs.get_working_hours().first.get_hours() == 8);
    REQUIRE(cs.get_working_hours().first.get_minutes() == 0);
    REQUIRE(cs.get_working_hours().second.get_hours() == 16);
    REQUIRE(cs.get_working_hours().second.get_minutes() == 0);
}

TEST_CASE("Cashier busy state transitions", "[Cashier]")
{
    Cashier cs("David", 1800);

    REQUIRE(cs.is_busy() == false);

    cs.make_busy();
    REQUIRE(cs.is_busy() == true);

    cs.make_free();
    REQUIRE(cs.is_busy() == false);
}

TEST_CASE("to_string function returns expected string", "[Cashier]")
{
    Cashier cs("Eve", 2200);
    cs.set_working_hours("09:00", "17:00");
    cs.make_busy();

    std::string str = cs.to_string();

    REQUIRE(str.find("Eve") != std::string::npos);
    REQUIRE(str.find("22.00") != std::string::npos);
    REQUIRE(str.find("9") != std::string::npos);
    REQUIRE(str.find("17") != std::string::npos);
    REQUIRE(str.find("busy") != std::string::npos);
}

TEST_CASE("Setters with edge values", "[Cashier]")
{
    Cashier cs("TestCashier", 1000);

    cs.set_name("");
    REQUIRE(cs.get_name() == "");

    cs.set_hourly_rate_cents(0);
    REQUIRE(cs.get_hourly_rate_cents() == 0);

    cs.set_working_hours("00:00", "00:00");
    REQUIRE(cs.get_working_hours().first.get_hours() == 0);
    REQUIRE(cs.get_working_hours().first.get_minutes() == 0);
    REQUIRE(cs.get_working_hours().second.get_hours() == 0);
    REQUIRE(cs.get_working_hours().second.get_minutes() == 0);

    cs.set_working_hours("23:00", "23:00");
    REQUIRE(cs.get_working_hours().first.get_hours() == 23);
    REQUIRE(cs.get_working_hours().first.get_minutes() == 0);
    REQUIRE(cs.get_working_hours().second.get_hours() == 23);
    REQUIRE(cs.get_working_hours().second.get_minutes() == 0);
}

TEST_CASE("Multiple setter calls", "[Cashier]")
{
    Cashier cs("Initial", 1000);

    cs.set_name("First");
    REQUIRE(cs.get_name() == "First");

    cs.set_name("Second");
    REQUIRE(cs.get_name() == "Second");

    cs.set_hourly_rate_cents(1500);
    REQUIRE(cs.get_hourly_rate_cents() == 1500);

    cs.set_hourly_rate_cents(2000);
    REQUIRE(cs.get_hourly_rate_cents() == 2000);

    cs.set_working_hours("08:00", "16:00");
    REQUIRE(cs.get_working_hours().first.get_hours() == 8);
    REQUIRE(cs.get_working_hours().first.get_minutes() == 0);
    REQUIRE(cs.get_working_hours().second.get_hours() == 16);
    REQUIRE(cs.get_working_hours().second.get_minutes() == 0);

    cs.set_working_hours("12:00", "20:00");
    REQUIRE(cs.get_working_hours().first.get_hours() == 12);
    REQUIRE(cs.get_working_hours().first.get_minutes() == 0);
    REQUIRE(cs.get_working_hours().second.get_hours() == 20);
    REQUIRE(cs.get_working_hours().second.get_minutes() == 0);
}
