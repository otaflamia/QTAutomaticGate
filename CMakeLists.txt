cmake_minimum_required(VERSION 3.16)
project(AutomaticGate LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Core SerialPort)

qt_add_executable(AutomaticGate
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    aboutdialog.cpp
    aboutdialog.h
    aboutdialog.ui
    logmanager.cpp
    logmanager.h
    serialcomm.cpp
    serialcomm.h
    resources.qrc
)

target_link_libraries(AutomaticGate PRIVATE
    Qt6::Widgets
    Qt6::Core
    Qt6::SerialPort
)

