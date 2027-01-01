#include "companion/application/app_info.hpp"

namespace companion::application {

AppInfo appInfo() {
    return {.name = "WFRP 2e Companion", .version = COMPANION_VERSION};
}

} // namespace companion::application
