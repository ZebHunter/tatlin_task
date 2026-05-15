cmake_minimum_required(VERSION 3.14)

project(tatlin LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(FetchContent)
FetchContent_Declare(
    json
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG v3.11.3
)
FetchContent_MakeAvailable(json)

if(MSVC)
    add_compile_options(/W4 /WX)
else()
    add_compile_options(-Wall -Wextra -Wpedantic -Werror)
endif()

add_library(tatlin_lib STATIC
    src/config.cpp
    src/tape.cpp
    src/sorter.cpp
)
target_include_directories(tatlin_lib PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_link_libraries(tatlin_lib PUBLIC nlohmann_json::nlohmann_json)

add_executable(tatlin src/main.cpp)
target_link_libraries(tatlin PRIVATE tatlin_lib)

enable_testing()
add_executable(tatlin_tests
    tests/main.cpp
    tests/test_config.cpp
    tests/test_tape.cpp
    tests/test_sorter.cpp
    tests/test_requirements.cpp
)
target_include_directories(tatlin_tests PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/libs" "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_compile_definitions(tatlin_tests PRIVATE "TATLIN_BIN=\"$<TARGET_FILE:tatlin>\"")
target_link_libraries(tatlin_tests PRIVATE tatlin_lib)
add_dependencies(tatlin_tests tatlin)
add_test(NAME tatlin_tests COMMAND tatlin_tests)
