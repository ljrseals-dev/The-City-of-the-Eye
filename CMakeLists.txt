cmake_minimum_required(VERSION 3.20)
project(CityOfTheEye VERSION 0.1.0 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/engine/CMakeLists.txt")
    add_subdirectory(engine)
else()
    message(WARNING "Fight-Game engine not found at ./engine — build systems only")
endif()

add_library(city_of_the_eye_systems INTERFACE)
target_include_directories(city_of_the_eye_systems INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/game)
add_executable(city_of_the_eye_smoke game/smoke_main.cpp)
target_link_libraries(city_of_the_eye_smoke PRIVATE city_of_the_eye_systems)

enable_testing()
add_test(NAME smoke COMMAND city_of_the_eye_smoke)

find_package(Python3 COMPONENTS Interpreter QUIET)
if(Python3_Interpreter_FOUND)
    add_test(NAME outer_circuit_gate_scene
        COMMAND ${Python3_EXECUTABLE} -m unittest discover -s tests -v)
    set_tests_properties(outer_circuit_gate_scene PROPERTIES WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR})
    add_test(NAME outer_circuit_gate_scene_validator
        COMMAND ${Python3_EXECUTABLE} tools/validate_scene.py)
    set_tests_properties(outer_circuit_gate_scene_validator PROPERTIES WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR})
    add_test(NAME outer_circuit_gate_obj_export
        COMMAND ${Python3_EXECUTABLE} -m unittest tests.test_outer_circuit_gate_obj_export -v)
    set_tests_properties(outer_circuit_gate_obj_export PROPERTIES WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR})
    add_custom_target(export_outer_circuit_gate
        COMMAND ${Python3_EXECUTABLE} tools/export_scene_obj.py
                --scene game/content/modules/outer_circuit_gate.scene.json
                --output ${CMAKE_CURRENT_BINARY_DIR}/outer_circuit_gate.obj
        WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
        COMMENT "Exporting deterministic Outer Circuit Gate geometry")
endif()
