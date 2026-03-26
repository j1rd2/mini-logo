cmake_minimum_required(VERSION 3.20)
project(TurtleInterpreter VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(raylib REQUIRED)

add_executable(TurtleInterpreter
    src/main.cpp
    src/App.cpp
    src/Console.cpp
    src/Interpreter.cpp
    src/Lexer.cpp
    src/Parser.cpp
    src/Renderer.cpp
    src/Turtle.cpp
    utils/TextUtils.cpp
)

target_include_directories(TurtleInterpreter PRIVATE include)

target_link_libraries(TurtleInterpreter PRIVATE raylib)