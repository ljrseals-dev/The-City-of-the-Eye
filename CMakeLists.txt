cmake_minimum_required(VERSION 3.20)
project(CityOfTheEye VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Expect the Fight-Game engine as a sibling or submodule at ./engine
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/engine/CMakeLists.txt")
    add_subdirectory(engine)
else()
    message(WARNING "Fight-Game engine not found at ./engine — build systems only")
endif()

# City of the Eye game library
add_library(city_of_the_eye_systems INTERFACE)
target_include_directories(city_of_the_eye_systems INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/game
)

# Future: add actual .cpp implementations and link against engine-ecs / engine-core
# target_link_libraries(city_of_the_eye_systems INTERFACE engine-ecs engine-core)

# Placeholder executable for early testing
add_executable(city_of_the_eye_smoke
    game/smoke_main.cpp
)
target_link_libraries(city_of_the_eye_smoke PRIVATE city_of_the_eye_systems)

enable_testing()
add_test(NAME smoke COMMAND city_of_the_eye_smoke)
