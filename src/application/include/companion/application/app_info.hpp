#pragma once

#include <string>

namespace companion::application {

struct AppInfo {
    std::string name;
    std::string version;
};

/// What the app calls itself. The version comes from CMakeLists.txt, its only source.
[[nodiscard]] AppInfo appInfo();

} // namespace companion::application
