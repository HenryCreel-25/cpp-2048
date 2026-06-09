cmake_minimum_required(VERSION 3.14)
project(cpp2048 VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(game2048
    src/main.cpp
    src/game.cpp
)

add_executable(test_game
    tests/test_game.cpp
    src/game.cpp
)

enable_testing()
add_test(NAME AllTests COMMAND test_game)
