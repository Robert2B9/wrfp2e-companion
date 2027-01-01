#include "companion/domain/profile.hpp"

#include <catch2/catch_test_macros.hpp>
#include <stdexcept>

using companion::domain::Characteristic;
using companion::domain::Profile;

TEST_CASE("A new profile has 0 everywhere") {
    const Profile profile;

    CHECK(profile.current(Characteristic::WeaponSkill) == 0);
    CHECK(profile.current(Characteristic::Magic) == 0);
    CHECK(profile.strengthBonus() == 0);
}

TEST_CASE("An advance adds 5 in the Main Profile and 1 in the Secondary (2eCore p. 27)") {
    Profile profile;
    profile.setStarting(Characteristic::WeaponSkill, 31);
    profile.setStarting(Characteristic::Fellowship, 28);
    profile.setStarting(Characteristic::Attacks, 1);
    profile.setStarting(Characteristic::Wounds, 11);

    profile.takeAdvance(Characteristic::WeaponSkill);
    profile.takeAdvance(Characteristic::WeaponSkill);
    profile.takeAdvance(Characteristic::Fellowship);
    profile.takeAdvance(Characteristic::Attacks);
    profile.takeAdvance(Characteristic::Wounds);

    CHECK(profile.current(Characteristic::WeaponSkill) == 41);
    CHECK(profile.current(Characteristic::Fellowship) == 33);
    CHECK(profile.current(Characteristic::Attacks) == 2);
    CHECK(profile.current(Characteristic::Wounds) == 12);
    CHECK(profile.starting(Characteristic::WeaponSkill) == 31);
    CHECK(profile.advancesTaken(Characteristic::WeaponSkill) == 2);
}

TEST_CASE("Modifiers count, remember their source, and aren't advances") {
    Profile profile;
    profile.setStarting(Characteristic::Agility, 30);

    profile.addModifier(Characteristic::Agility, {.amount = 5, .source = "Test Talent"});
    profile.addModifier(Characteristic::Agility, {.amount = -10, .source = "Test Injury"});

    CHECK(profile.current(Characteristic::Agility) == 25);
    CHECK(profile.advancesTaken(Characteristic::Agility) == 0);
    REQUIRE(profile.modifiers(Characteristic::Agility).size() == 2);
    CHECK(profile.modifiers(Characteristic::Agility).front().source == "Test Talent");
    CHECK(profile.modifiers(Characteristic::Strength).empty());
}

TEST_CASE("The bonuses are the tens digits of S and T and follow every change (2eCore p. 18)") {
    Profile profile;
    profile.setStarting(Characteristic::Strength, 38);
    profile.setStarting(Characteristic::Toughness, 40);
    CHECK(profile.strengthBonus() == 3);
    CHECK(profile.toughnessBonus() == 4);

    SECTION("an advance can raise the bonus") {
        profile.takeAdvance(Characteristic::Strength);
        CHECK(profile.strengthBonus() == 4);
    }
    SECTION("a modifier can lower it") {
        profile.addModifier(Characteristic::Toughness, {.amount = -1, .source = "Test Injury"});
        CHECK(profile.toughnessBonus() == 3);
    }
    SECTION("under 10 there is none") {
        profile.setStarting(Characteristic::Strength, 9);
        CHECK(profile.strengthBonus() == 0);
    }
}

TEST_CASE("A new starting value keeps the advances") {
    Profile profile;
    profile.setStarting(Characteristic::Intelligence, 24);
    profile.takeAdvance(Characteristic::Intelligence);

    profile.setStarting(Characteristic::Intelligence, 31);

    CHECK(profile.current(Characteristic::Intelligence) == 36);
}

TEST_CASE("No characteristic goes below 0") {
    Profile profile;
    profile.setStarting(Characteristic::WillPower, 5);
    profile.addModifier(Characteristic::WillPower, {.amount = -10, .source = "Test Curse"});

    CHECK(profile.current(Characteristic::WillPower) == 0);
    CHECK_THROWS_AS(profile.setStarting(Characteristic::WillPower, -1), std::invalid_argument);
}
