cmake_minimum_required(VERSION 3.16)
project(LoadRunner CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ── Sources ──────────────────────────────────────────────────────────────────
set(SOURCES
    src/main.cpp
    src/Area.cpp
    src/Engine.cpp
    src/Stats.cpp
    src/Game.cpp
)

add_executable(loadrunner ${SOURCES})

# ── SFML ─────────────────────────────────────────────────────────────────────
find_package(SFML 2.5 COMPONENTS graphics window system REQUIRED)
target_link_libraries(loadrunner PRIVATE sfml-graphics sfml-window sfml-system)

# ── Compiler warnings ─────────────────────────────────────────────────────────
target_compile_options(loadrunner PRIVATE -Wall -Wextra -Wpedantic)
