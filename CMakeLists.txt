cmake_minimum_required(VERSION 3.16)

project(SFMLProject LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(SFML 3.0 COMPONENTS Graphics Window System Audio REQUIRED)

add_executable(sfml-app
    main.cpp
    Game.cpp
    GameEvents.cpp
    GameUpdate.cpp
    GameRender.cpp
    Tank.cpp
    Menu.cpp
    Battlefield.cpp
    Explosion.cpp
    SaveSystem.cpp
)
target_include_directories(sfml-app PRIVATE
    ${PROJECT_SOURCE_DIR}
)

target_link_libraries(sfml-app PRIVATE
    SFML::Graphics
    SFML::Window
    SFML::System
    SFML::Audio
)

file(COPY ${PROJECT_SOURCE_DIR}/assets
     DESTINATION ${CMAKE_BINARY_DIR})

target_compile_options(sfml-app PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)