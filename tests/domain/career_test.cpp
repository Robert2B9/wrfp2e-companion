#include "companion/domain/career.hpp"

#include <catch2/catch_test_macros.hpp>
#include <stdexcept>

using companion::domain::AdvanceScheme;
using companion::domain::Characteristic;

TEST_CASE("A scheme is written as in the book and counted in advances (2eCore p. 27)") {
    AdvanceScheme scheme;
    scheme.set(Characteristic::Agility, 20);
    scheme.set(Characteristic::Wounds, 2);

    CHECK(scheme.advances(Characteristic::Agility) == 4);
    CHECK(scheme.advances(Characteristic::Wounds) == 2);
    CHECK(scheme.advances(Characteristic::Magic) == 0);
}

TEST_CASE("A scheme refuses amounts that aren't a whole number of advances") {
    AdvanceScheme scheme;

    CHECK_THROWS_AS(scheme.set(Characteristic::Agility, 12), std::invalid_argument);
    CHECK_THROWS_AS(scheme.set(Characteristic::Wounds, -1), std::invalid_argument);
    CHECK(scheme.advances(Characteristic::Agility) == 0);
}
