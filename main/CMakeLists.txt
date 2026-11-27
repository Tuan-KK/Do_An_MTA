cmake_minimum_required(VERSION 3.28)
project(Voidline LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)

FetchContent_Declare(
    SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.0.0
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(SFML)

add_executable(main
    src/main.cpp
    src/Game.cpp
    src/Player.cpp
    src/Enemy.cpp
    src/Bullet.cpp
    src/Particle.cpp
    src/Audio.cpp
)

target_include_directories(main PRIVATE src)

target_link_libraries(main PRIVATE
    SFML::Graphics
    SFML::Audio
)

if(UNIX AND NOT APPLE)
    target_link_libraries(main PRIVATE pthread)
endif()
