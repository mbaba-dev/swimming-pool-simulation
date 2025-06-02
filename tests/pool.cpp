#include <catch2/catch_all.hpp>
#include <memory>
#include <vector>
#include "../src/pool.hpp"
#include "../src/attraction.hpp"
#include "../src/employee.hpp"
#include "../src/client.hpp"
#include "../src/track.hpp"
#include "../src/instructor.hpp"
#include "../src/time_of_day.hpp"

TEST_CASE("Pool construction", "[Pool]") {
    Pool pool;
    REQUIRE(pool.get_attraction_pointers().empty());
    REQUIRE(pool.get_employee_pointers().empty());
    REQUIRE(pool.get_client_pointers().empty());
}

TEST_CASE("Pool open tracks, attractions, and available instructors", "[Pool][Open]") {
    Pool pool;

    // --- Tracks ---
    Attraction base_track1("Track1", 10);
    base_track1.set_working_hours("08:00", "12:00");
    Track track1(base_track1, SkillLevel::BEGINNER);

    Attraction base_track2("Track2", 10);
    base_track2.set_working_hours("10:00", "18:00");
    Track track2(base_track2, SkillLevel::ADVANCED);

    pool.add_attraction(std::make_unique<Track>(track1));
    pool.add_attraction(std::make_unique<Track>(track2));

    // --- Non-track Attraction ---
    Attraction sauna("Sauna", 5);
    sauna.set_working_hours("09:00", "17:00");
    pool.add_attraction(std::make_unique<Attraction>(sauna));

    // --- Instructors ---
    Instructor instructor1("Alice", 2000, 3);
    instructor1.set_working_hours("07:00", "11:00");
    Instructor instructor2("Bob", 2500, 2);
    instructor2.set_working_hours("15:00", "20:00");
    pool.add_employee(std::make_unique<Instructor>(instructor1));
    pool.add_employee(std::make_unique<Instructor>(instructor2));

    SECTION("get_open_tracks returns only tracks open at given time") {
        TimeOfDay t1("09:00");
        auto open_tracks = pool.get_open_tracks(t1);
        REQUIRE(open_tracks.size() == 1);
        REQUIRE(open_tracks[0]->get_name() == "Track1");

        TimeOfDay t2("11:00");
        open_tracks = pool.get_open_tracks(t2);
        REQUIRE(open_tracks.size() == 2);

        TimeOfDay t3("13:00");
        open_tracks = pool.get_open_tracks(t3);
        REQUIRE(open_tracks.size() == 1);
        REQUIRE(open_tracks[0]->get_name() == "Track2");

        TimeOfDay t4("19:00");
        open_tracks = pool.get_open_tracks(t4);
        REQUIRE(open_tracks.empty());
    }

    SECTION("get_open_attractions returns only non-track attractions open at given time") {
        TimeOfDay t1("08:30");
        auto open_attractions = pool.get_open_attractions(t1);
        REQUIRE(open_attractions.empty());

        TimeOfDay t2("09:30");
        open_attractions = pool.get_open_attractions(t2);
        REQUIRE(open_attractions.size() == 1);
        REQUIRE(open_attractions[0]->get_name() == "Sauna");

        TimeOfDay t3("18:00");
        open_attractions = pool.get_open_attractions(t3);
        REQUIRE(open_attractions.empty());
    }

    SECTION("get_available_instructors returns only instructors available at given time") {
        TimeOfDay t1("08:00");
        auto available = pool.get_available_instructors(t1);
        REQUIRE(available.size() == 1);
        REQUIRE(available[0]->get_name() == "Alice");

        TimeOfDay t2("16:00");
        available = pool.get_available_instructors(t2);
        REQUIRE(available.size() == 1);
        REQUIRE(available[0]->get_name() == "Bob");

        TimeOfDay t3("12:00");
        available = pool.get_available_instructors(t3);
        REQUIRE(available.empty());
    }
}

std::unique_ptr<Attraction> make_attraction(const std::string& name, unsigned cap = 10)
{
    return std::make_unique<Attraction>(name, cap);
}

std::unique_ptr<Employee> make_employee(const std::string& name, unsigned rate = 1000)
{
    return std::make_unique<Employee>(name, rate);
}

std::unique_ptr<Client> make_client(
    const std::string& fname,
    const std::string& lname,
    bool disc = false,
    const std::string& skill = "beginner"
)  {
    return std::make_unique<Client>(fname, lname, disc, skill);
}

TEST_CASE("Pool Attraction management", "[Pool]")
{
    Pool pool;
    auto a1 = make_attraction("A1");
    auto a2 = make_attraction("A2");
    auto a3 = make_attraction("A3");
    Attraction* p1 = a1.get();
    Attraction* p2 = a2.get();
    Attraction* p3 = a3.get();

    SECTION("Add multiple attractions and check order")
    {
        pool.add_attraction(std::move(a1));
        pool.add_attraction(std::move(a2));
        pool.add_attraction(std::move(a3));
        auto ptrs = pool.get_attraction_pointers();
        REQUIRE(ptrs.size() == 3);
        REQUIRE(ptrs[0] == p1);
        REQUIRE(ptrs[1] == p2);
        REQUIRE(ptrs[2] == p3);
    }

    SECTION("has_attraction returns false for never-added pointer")
    {
        REQUIRE_FALSE(pool.has_attraction(p1));
    }

    SECTION("Remove one attraction, others remain")
    {
        pool.add_attraction(std::move(a1));
        pool.add_attraction(std::move(a2));
        pool.add_attraction(std::move(a3));
        pool.remove_attraction(p2);
        auto ptrs = pool.get_attraction_pointers();
        REQUIRE(ptrs.size() == 2);
        REQUIRE(ptrs[0] == p1);
        REQUIRE(ptrs[1] == p3);
        REQUIRE(pool.has_attraction(p1));
        REQUIRE_FALSE(pool.has_attraction(p2));
        REQUIRE(pool.has_attraction(p3));
    }

    SECTION("Remove all attractions one by one")
    {
        pool.add_attraction(std::move(a1));
        pool.add_attraction(std::move(a2));
        pool.add_attraction(std::move(a3));
        pool.remove_attraction(p1);
        pool.remove_attraction(p2);
        pool.remove_attraction(p3);
        REQUIRE(pool.get_attraction_pointers().empty());
    }

    SECTION("Remove from empty throws")
    {
        REQUIRE_THROWS_AS(pool.remove_attraction(p1), std::invalid_argument);
    }

    SECTION("Remove same pointer twice throws")
    {
        pool.add_attraction(std::move(a1));
        pool.remove_attraction(p1);
        REQUIRE_THROWS_AS(pool.remove_attraction(p1), std::invalid_argument);
    }
}

TEST_CASE("Pool Employee management", "[Pool]")
{
    Pool pool;
    auto e1 = make_employee("E1");
    auto e2 = make_employee("E2");
    Employee* p1 = e1.get();
    Employee* p2 = e2.get();

    pool.add_employee(std::move(e1));
    pool.add_employee(std::move(e2));

    SECTION("get_employee_pointers reflects current state")
    {
        auto ptrs = pool.get_employee_pointers();
        REQUIRE(ptrs.size() == 2);
        REQUIRE(ptrs[0] == p1);
        REQUIRE(ptrs[1] == p2);
    }

    SECTION("has_employee works for present and absent")
    {
        REQUIRE(pool.has_employee(p1));
        REQUIRE(pool.has_employee(p2));
        Employee dummy("Dummy", 100);
        REQUIRE_FALSE(pool.has_employee(&dummy));
    }

    SECTION("Remove one employee, check state")
    {
        pool.remove_employee(p1);
        REQUIRE_FALSE(pool.has_employee(p1));
        REQUIRE(pool.has_employee(p2));
        auto ptrs = pool.get_employee_pointers();
        REQUIRE(ptrs.size() == 1);
        REQUIRE(ptrs[0] == p2);
    }

    SECTION("Remove all, then remove again throws")
    {
        pool.remove_employee(p1);
        pool.remove_employee(p2);
        REQUIRE(pool.get_employee_pointers().empty());
        REQUIRE_THROWS_AS(pool.remove_employee(p1), std::invalid_argument);
    }
}

TEST_CASE("Pool Client management", "[Pool]")
{
    Pool pool;
    auto c1 = make_client("Alice", "Smith");
    auto c2 = make_client("Bob", "Jones", true, "advanced");
    Client* p1 = c1.get();
    Client* p2 = c2.get();

    pool.add_client(std::move(c1));
    pool.add_client(std::move(c2));

    SECTION("get_client_pointers reflects current state")
    {
        auto ptrs = pool.get_client_pointers();
        REQUIRE(ptrs.size() == 2);
        REQUIRE(ptrs[0] == p1);
        REQUIRE(ptrs[1] == p2);
    }

    SECTION("has_client works for present and absent")
    {
        REQUIRE(pool.has_client(p1));
        REQUIRE(pool.has_client(p2));
        Client dummy("X", "Y", false, "beginner");
        REQUIRE_FALSE(pool.has_client(&dummy));
    }

    SECTION("Remove one client, check state")
    {
        pool.remove_client(p2);
        REQUIRE(pool.has_client(p1));
        REQUIRE_FALSE(pool.has_client(p2));
        auto ptrs = pool.get_client_pointers();
        REQUIRE(ptrs.size() == 1);
        REQUIRE(ptrs[0] == p1);
    }

    SECTION("Remove all, then remove again throws")
    {
        pool.remove_client(p1);
        pool.remove_client(p2);
        REQUIRE(pool.get_client_pointers().empty());
        REQUIRE_THROWS_AS(pool.remove_client(p1), std::invalid_argument);
    }
}

TEST_CASE("Pool mixed operations and pointer integrity", "[Pool]")
{
    Pool pool;
    auto a1 = make_attraction("A1");
    auto e1 = make_employee("E1");
    auto c1 = make_client("C1", "L1");
    Attraction* ap = a1.get();
    Employee* ep = e1.get();
    Client* cp = c1.get();

    pool.add_attraction(std::move(a1));
    pool.add_employee(std::move(e1));
    pool.add_client(std::move(c1));

    REQUIRE(pool.has_attraction(ap));
    REQUIRE(pool.has_employee(ep));
    REQUIRE(pool.has_client(cp));

    pool.remove_attraction(ap);
    REQUIRE_FALSE(pool.has_attraction(ap));
    REQUIRE(pool.has_employee(ep));
    REQUIRE(pool.has_client(cp));

    pool.remove_employee(ep);
    REQUIRE_FALSE(pool.has_employee(ep));
    REQUIRE(pool.has_client(cp));

    pool.remove_client(cp);
    REQUIRE_FALSE(pool.has_client(cp));
}

TEST_CASE("Pool edge cases", "[Pool]")
{
    Pool pool;

    // Add and remove interleaved
    auto a1 = make_attraction("A1");
    auto a2 = make_attraction("A2");
    Attraction* p1 = a1.get();
    Attraction* p2 = a2.get();
    pool.add_attraction(std::move(a1));
    pool.add_attraction(std::move(a2));
    pool.remove_attraction(p1);
    auto ptrs = pool.get_attraction_pointers();
    REQUIRE(ptrs.size() == 1);
    REQUIRE(ptrs[0] == p2);

    // Add, remove, add again (new pointer)
    auto a3 = make_attraction("A3");
    Attraction* p3 = a3.get();
    pool.add_attraction(std::move(a3));
    REQUIRE(pool.has_attraction(p3));
    pool.remove_attraction(p3);
    auto a4 = make_attraction("A4");
    Attraction* p4 = a4.get();
    pool.add_attraction(std::move(a4));
    REQUIRE(pool.has_attraction(p4));
}
