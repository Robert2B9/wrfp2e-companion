include(FetchContent)
FetchContent_Declare(Catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG 08092139210881f01a34e60c5f2fd6afa0ea4024 # v3.16.1
    SYSTEM
)
FetchContent_MakeAvailable(Catch2)
list(APPEND CMAKE_MODULE_PATH ${Catch2_SOURCE_DIR}/extras)
include(Catch)

add_executable(core_tests
    application/app_info_test.cpp
    domain/career_path_test.cpp
    domain/career_test.cpp
    domain/profile_test.cpp
    domain/rounding_test.cpp
)
target_link_libraries(core_tests PRIVATE companion_application Catch2::Catch2WithMain)
companion_compiler_settings(core_tests)
catch_discover_tests(core_tests)

if(COMPANION_BUILD_UI)
    add_executable(ui_tests ui/main_window_test.cpp)
    target_link_libraries(ui_tests PRIVATE companion_ui companion_uiplugin Catch2::Catch2)
    companion_compiler_settings(ui_tests)
    # One test instead of catch_discover_tests: that would start the program during the
    # build, when Windows can't find Qt's DLLs yet.
    add_test(NAME ui_tests COMMAND ui_tests)
    set_tests_properties(ui_tests PROPERTIES
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen;QT_QUICK_BACKEND=software")
endif()
