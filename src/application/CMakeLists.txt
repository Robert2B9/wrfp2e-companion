# Application: what the app can do (use cases), and the interfaces it needs from outside.
# Uses the domain. Never Qt, files or the network.
add_library(companion_application STATIC src/app_info.cpp)
target_include_directories(companion_application PUBLIC include)
target_link_libraries(companion_application PUBLIC companion_domain)
target_compile_definitions(companion_application
                           PRIVATE COMPANION_VERSION="${PROJECT_VERSION}")
companion_compiler_settings(companion_application)
