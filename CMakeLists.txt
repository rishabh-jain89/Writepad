cmake_minimum_required(VERSION 3.6)
project(WritePad)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)
add_executable(WritePad
        main.cpp
        notepad.cpp
        notepad.h
        findReplaceDialog.cpp
        findReplaceDialog.h
)

target_link_libraries(WritePad PRIVATE Qt6::Widgets)