cmake_minimum_required(VERSION 3.16)

project(TreeWidgetTest LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_AUTOMOC ON)

set(FF_SRC ../../../fedem-mdb/fedem-foundation/src)
set(TEST0 TestTreeWidget)
set(TEST1 TestFFuListView)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

include_directories(../.. ${FF_SRC})

add_subdirectory(.. FFuLib)
add_subdirectory(${FF_SRC}/FFaLib/FFaString FFaString)
add_subdirectory(${FF_SRC}/FFaLib/FFaTypeCheck FFaTypeCheck)

add_executable(${TEST0} main.C)
add_executable(${TEST1} test_ffulistview.C)

target_link_libraries(${TEST0} PRIVATE Qt6::Widgets)
target_link_libraries(${TEST1} FFuQtComponents)
