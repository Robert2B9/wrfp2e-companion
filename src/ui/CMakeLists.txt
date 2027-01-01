# UI: views (QML) and controllers (C++). The only layer so far that knows Qt.
find_package(Qt6 6.4 REQUIRED COMPONENTS Quick QuickControls2)
qt_standard_project_setup()

# The screens are a library, so that the tests can open them too.
qt_add_library(companion_ui STATIC)
qt_add_qml_module(companion_ui
    URI Companion
    VERSION 1.0
    RESOURCE_PREFIX /qt/qml
    OUTPUT_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/Companion
    QML_FILES Main.qml
    SOURCES app_controller.hpp app_controller.cpp main_window.hpp main_window.cpp
)
target_include_directories(companion_ui PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(companion_ui
    PUBLIC companion_application Qt6::Quick
    PRIVATE Qt6::QuickControls2
)
companion_compiler_settings(companion_ui)
if(NOT MSVC)
    # Qt generates C++ from the QML files, and that code reuses names of parameters.
    target_compile_options(companion_ui PRIVATE -Wno-shadow)
endif()

qt_add_executable(companion_app app/main.cpp)
set_target_properties(companion_app PROPERTIES
    OUTPUT_NAME wfrp2e-companion
    WIN32_EXECUTABLE ON
)
target_link_libraries(companion_app PRIVATE companion_ui companion_uiplugin)
companion_compiler_settings(companion_app)
