# CMakeLists.txt
cmake_minimum_required(VERSION 3.10)

project(cakeMachine)

set(CMAKE_CXX_STANDARD 11)

find_package(SFML 2.6 COMPONENTS graphics window system REQUIRED)

add_executable(cakeMachine src/main.cpp)
target_link_libraries(cakeMachine sfml-graphics sfml-window sfml-system)

file(COPY assets DESTINATION ${CMAKE_CURRENT_BINARY_DIR})
configure_file(employee_ids.txt employee_ids.txt COPYONLY)
configure_file(menu.txt menu.txt COPYONLY)
