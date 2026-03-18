cmake_minimum_required(VERSION 3.16)
project(llama-desktop VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets Network)

set(SOURCES
    main.cpp
    mainwindow.cpp
    config.cpp
    theme.cpp
    servermanager.cpp
    gpuinfo.cpp
    terminal.cpp
    modelmanager.cpp
    benchmarkwidget.cpp
    commandpalette.cpp
    toastnotification.cpp
)

set(HEADERS
    mainwindow.h
    config.h
    theme.h
    servermanager.h
    gpuinfo.h
    terminal.h
    modelmanager.h
    benchmarkwidget.h
    commandpalette.h
    toastnotification.h
)

add_executable(llama-desktop ${SOURCES} ${HEADERS})

target_link_libraries(llama-desktop PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::Network
)

