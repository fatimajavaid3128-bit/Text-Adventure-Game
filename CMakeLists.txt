cmake_minimum_required(VERSION 3.16)
project(TextAdventureGame C CXX)
set(CMAKE_CXX_STANDARD 17)

include(FetchContent)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
FetchContent_Declare(raylib
  URL https://github.com/raysan5/raylib/archive/refs/tags/5.5.tar.gz)
FetchContent_MakeAvailable(raylib)

# ==========================================================
add_executable(main
    main.cpp
    Gamefunction.cpp
    Location.cpp
    Minigame.cpp
    Player.cpp
)
target_link_libraries(main PRIVATE raylib)