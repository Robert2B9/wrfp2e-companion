# Domain: characters and the rules of the game. Uses only the C++ standard library.
add_library(companion_domain STATIC src/profile.cpp)
target_include_directories(companion_domain PUBLIC include)
companion_compiler_settings(companion_domain)
