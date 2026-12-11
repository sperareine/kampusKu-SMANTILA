cmake_minimum_required(VERSION 3.21)

project(KampusKu LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(MSVC)
    add_compile_options(/Zc:__cplusplus)
endif()

find_package(Qt6 REQUIRED COMPONENTS Quick QuickControls2)
qt_standard_project_setup(REQUIRES 6.5)

qt_add_executable(kampusku main.cpp)
qt_add_qml_module(kampusku URI KampusKu VERSION 1.0
    QML_FILES Main.qml
    RESOURCES universities.json faq.json)
target_link_libraries(kampusku PRIVATE Qt6::Quick Qt6::QuickControls2)
