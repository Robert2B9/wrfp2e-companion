#include "companion/application/app_info.hpp"

#include <catch2/catch_test_macros.hpp>

TEST_CASE("The app knows its name and version") {
    const auto info = companion::application::appInfo();

    CHECK(info.name == "WFRP 2e Companion");
    CHECK_FALSE(info.version.empty());
}
