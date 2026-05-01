cmake_minimum_required(VERSION 3.21)

# PhysicsTeacherCpp
# -----------------
# This project is intentionally organized like a small professional desktop app.
# It uses Qt Widgets because Qt gives us tabs, tables, forms, custom drawing,
# buttons, scroll areas, and persistent settings without forcing us to write a
# low-level GUI framework ourselves.
project(PhysicsTeacherCpp VERSION 1.0.0 LANGUAGES CXX)

# Qt's MOC system generates C++ code for signals and slots. AUTOMOC keeps the
# build simple by allowing CMake to run MOC automatically when it sees Q_OBJECT.
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# C++17 is a safe baseline for modern Qt6 projects and MinGW/MSVC builds.
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Locate Qt6 Widgets. If CMake cannot find this package, pass -DCMAKE_PREFIX_PATH
# to your Qt install, for example C:/Qt/6.11.0/mingw_64.
find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(PhysicsTeacherCpp
    src/main.cpp
    src/core/PhysicsModels.h
    src/core/PhysicsModels.cpp
    src/core/CourseContent.h
    src/core/CourseContent.cpp
    src/ui/MainWindow.h
    src/ui/MainWindow.cpp
    src/ui/VisualizerWidget.h
    src/ui/VisualizerWidget.cpp
)

target_link_libraries(PhysicsTeacherCpp PRIVATE Qt6::Widgets)

# On Windows GUI apps normally do not need a console window. Keeping WIN32 off in
# early versions makes debugging easier because qDebug/stdout can still be seen.
# You can add WIN32 later when packaging the polished release.

if (MSVC)
    target_compile_options(PhysicsTeacherCpp PRIVATE /W4 /permissive-)
else()
    target_compile_options(PhysicsTeacherCpp PRIVATE -Wall -Wextra -Wpedantic)
endif()
