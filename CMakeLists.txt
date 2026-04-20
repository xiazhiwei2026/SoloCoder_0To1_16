cmake_minimum_required(VERSION 3.11)
project(GaussianFilterDemo)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt5 REQUIRED COMPONENTS Core Widgets Gui)
find_package(OpenCV REQUIRED)

include_directories(${OpenCV_INCLUDE_DIRS})

add_executable(GaussianFilterDemo WIN32
    main.cpp
    MainWindow.h
    MainWindow.cpp
    GaussianFilter.h
    GaussianFilter.cpp
)

target_link_libraries(GaussianFilterDemo
    Qt5::Core
    Qt5::Widgets
    Qt5::Gui
    ${OpenCV_LIBS}
)
