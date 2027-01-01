#include "companion/domain/rounding.hpp"

#include <catch2/catch_test_macros.hpp>

using companion::domain::halfRoundedUp;

TEST_CASE("An unlearned basic skill uses half the characteristic, rounded up (2eCore pp. 88-89)") {
    CHECK(halfRoundedUp(40) == 20);
    CHECK(halfRoundedUp(31) == 16);
    CHECK(halfRoundedUp(1) == 1);
    CHECK(halfRoundedUp(0) == 0);
}
