#include "companion/domain/career_path.hpp"

#include <catch2/catch_test_macros.hpp>
#include <string>
#include <utility>

using companion::domain::Career;
using companion::domain::CareerPath;
using companion::domain::Characteristic;
using companion::domain::Profile;

namespace {

Career careerWith(std::string name, int fellowship, int weaponSkill) {
    Career career{.name = std::move(name), .scheme = {}};
    career.scheme.set(Characteristic::Fellowship, fellowship);
    career.scheme.set(Characteristic::WeaponSkill, weaponSkill);
    return career;
}

} // namespace

TEST_CASE("A career allows the advances in its scheme and no others (2eCore p. 27)") {
    const CareerPath path(careerWith("Test Baker", 10, 0));
    Profile profile;

    CHECK(path.advancesLeft(profile, Characteristic::Fellowship) == 2);
    CHECK(path.advancesLeft(profile, Characteristic::WeaponSkill) == 0);

    profile.takeAdvance(Characteristic::Fellowship);
    CHECK(path.advancesLeft(profile, Characteristic::Fellowship) == 1);

    profile.takeAdvance(Characteristic::Fellowship);
    CHECK(path.advancesLeft(profile, Characteristic::Fellowship) == 0);
}

TEST_CASE("In a new career the higher of both schemes counts (2eCore p. 28)") {
    CareerPath path(careerWith("Test Baker", 20, 15));
    Profile profile;
    for (int i = 0; i < 4; ++i) {
        profile.takeAdvance(Characteristic::Fellowship);
    }

    path.enter(careerWith("Test Captain", 30, 5));

    SECTION("where the new one is higher, only the difference is left") {
        CHECK(path.advancesLeft(profile, Characteristic::Fellowship) == 2);
    }
    SECTION("where the old one is higher, it stays") {
        CHECK(path.advancesLeft(profile, Characteristic::WeaponSkill) == 3);
    }
}

TEST_CASE("The path remembers every career, and the last is the current one") {
    CareerPath path(careerWith("Test Baker", 10, 0));
    CHECK(path.current().name == "Test Baker");

    path.enter(careerWith("Test Captain", 0, 10));

    CHECK(path.current().name == "Test Captain");
    REQUIRE(path.careers().size() == 2);
    CHECK(path.careers().front().name == "Test Baker");
}

TEST_CASE("More advances than allowed leave 0, not less") {
    const CareerPath path(careerWith("Test Baker", 0, 0));
    Profile profile;
    profile.takeAdvance(Characteristic::Fellowship);

    CHECK(path.advancesLeft(profile, Characteristic::Fellowship) == 0);
}
