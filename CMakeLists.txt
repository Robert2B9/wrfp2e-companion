cmake_minimum_required(VERSION 3.24)

project(wfrp2e_companion VERSION 0.0.1 LANGUAGES CXX)

option(COMPANION_BUILD_UI "Build the screens (needs Qt)" ON)
option(COMPANION_WARNINGS_AS_ERRORS "Treat compiler warnings as errors" OFF)
option(COMPANION_SANITIZE "Find memory errors while the tests run (GCC and Clang)" OFF)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(cmake/CompilerSettings.cmake)

# The order shows the direction of the dependencies: each layer may use only the
# ones above it (docs/design.md, section 3).
add_subdirectory(src/domain)
add_subdirectory(src/application)
if(COMPANION_BUILD_UI)
    add_subdirectory(src/ui)
endif()

include(CTest)
if(BUILD_TESTING)
    add_subdirectory(tests)
endif()
