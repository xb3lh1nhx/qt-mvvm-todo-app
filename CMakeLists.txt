cmake_minimum_required(VERSION 3.23)

project(TodoApp
    LANGUAGES CXX
    VERSION 0.1.0
)

set(CMAKE_CXX_STANDARD 17)

find_package(Qt5 COMPONENTS Core Widgets Gui REQUIRED)

add_executable(TodoApp)

add_subdirectory(src)

target_link_libraries(TodoApp PRIVATE
    Qt5::Core
    Qt5::Widgets
    Qt5::Gui
)

