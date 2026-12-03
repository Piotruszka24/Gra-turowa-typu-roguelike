cmake_minimum_required(VERSION 3.16)
project(GraRoguelike VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Biblioteka z logik¹ gry
add_library(roguelike_core
    src/Przeciwnik.cpp
)
target_include_directories(roguelike_core PUBLIC include)

# Plik wykonywalny gry
add_executable(roguelike src/main.cpp)
target_link_libraries(roguelike PRIVATE roguelike_core)