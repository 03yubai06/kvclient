cmake_minimum_required(VERSION 3.16)
project(kvclient)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Network)

qt_standard_project_setup()

qt_add_executable(kvclient
    main.cpp
    mainwindow.h
    mainwindow.cpp
)

target_link_libraries(kvclient PRIVATE
    Qt6::Widgets
    Qt6::Network
)
