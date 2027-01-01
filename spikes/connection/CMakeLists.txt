# Throwaway test for milestone 0. Not part of the app.
cmake_minimum_required(VERSION 3.21)
project(connection_test LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 6.4 REQUIRED COMPONENTS Quick WebSockets)
qt_standard_project_setup()

qt_add_executable(client client.cpp)
qt_add_resources(client qml PREFIX / FILES Client.qml)
target_link_libraries(client PRIVATE Qt6::Quick Qt6::WebSockets)

# A browser can't accept connections, so the host is only built for PCs.
if(NOT EMSCRIPTEN)
    qt_add_executable(host host.cpp)
    target_link_libraries(host PRIVATE Qt6::WebSockets)
endif()
