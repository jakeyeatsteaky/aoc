cmake_minimum_required(VERSION 3.20)
set(PROJECT_NAME aoc2026)

project(${PROJECT_NAME} LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(PLATFORM ${CMAKE_SYSTEM_NAME})
message("Building for platform: ${PLATFORM}")

set(USE_ADDRESS_SANITIZER OFF CACHE BOOL "" FORCE)
set(USE_HARDMODE ON CACHE BOOL "" FORCE)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

message("Using address sanitizer set to: ${USE_ADDRESS_SANITIZER}")
message("Using compiler flags set to: ${USE_HARDMODE}")
message("Update options in CMake cache")

option(DAY_1 OFF)
option(DAY_2 OFF)
option(DAY_3 OFF)
option(DAY_4 ON)
#!!Option!!#

set(SOURCES "${CMAKE_SOURCE_DIR}/utilities/util.cpp")

if (DAY_1) 
    set (SOURCES ${SOURCES} "./Day1/day1.cpp")
elseif(DAY_2)
    set (SOURCES ${SOURCES} "./Day2/main.cpp")
elseif(DAY_3)
    set (SOURCES ${SOURCES} "./Day3/main.cpp")
elseif(DAY_4)
	set (SOURCES ${SOURCES} "./Day4/main.cpp")
#!!!Source!!!#
endif()

message(STATUS ${SOURCES})

add_executable(${PROJECT_NAME} ${SOURCES})

target_include_directories(${PROJECT_NAME} PRIVATE ${PROJECT_SOURCE_DIR}/utilities)

# enable_testing()

# include(FetchContent)
# FetchContent_Declare(
        # googletest
        # GIT_REPOSITORY https://github.com/google/googletest.git
        # GIT_TAG        v1.17.0
# )

# set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
# FetchContent_MakeAvailable(googletest)

# set(FETCHCONTENT_BASE_DIR "${CMAKE_SOURCE_DIR}/external")
# FetchContent_Declare(
    # SDL3
    # GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
    # GIT_TAG release-3.2.0
# )

# FetchContent_MakeAvailable(SDL3)

# target_link_libraries(${PROJECT_NAME} PRIVATE SDL3::SDL3)

# include(GoogleTest)
# function(register_test NAME)
#   add_executable(${NAME} ${ARGN})
#   target_include_directories(${NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
#   target_link_libraries(${NAME} PRIVATE GTest::gtest_main)
#   gtest_discover_tests(${NAME})
# endfunction()

# register_test(${PROJECT_TESTS_NAME} ${TEST_SRCS} ${SOURCES} ${HEADERS})

add_custom_target(run
    COMMAND $<TARGET_FILE:${PROJECT_NAME}>
    DEPENDS ${PROJECT_NAME}
    WORKING_DIRECTORY ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}
)

# add_custom_target(run_tests
#     COMMAND ${CMAKE_CTEST_COMMAND} --output-on-failure
#     DEPENDS ${PROJECT_TESTS_NAME}
# )

if (USE_HARDMODE)
    if(MSVC)
        target_compile_options(${PROJECT_NAME} PRIVATE
        /W4
        /WX
        /permissive-
        /w14242  # Narrowing conversions
        /w14254  # Lossy conversions in expressions
        /w14365  # Signed/unsigned conversions
        /w14456  # Local variable shadowing
        /w14457  # Parameter shadowing
        /w14458  # Member shadowing
        /w14459  # Global variable shadowing
        /w14263  # Virtual function override mismatch
        /w14265  # Non-virtual destructor
        /w14266  # Hidden virtual function
    )
    else()
        target_compile_options(${PROJECT_NAME} PRIVATE
            -Wall
            -Wextra
            -Wpedantic
            -Wconversion
            -Wsign-conversion
            -Wshadow
            -Wnon-virtual-dtor
            -Woverloaded-virtual
            -Wold-style-cast
            -Wnull-dereference
            -Wdouble-promotion
            -Wformat=2
        )
  endif()
endif()

if (USE_ADDRESS_SANITIZER)
  if (CMAKE_BUILD_TYPE STREQUAL "Debug" AND NOT MSVC)
    add_compile_options(
            -g
            -fno-omit-frame-pointer
            -fsanitize=address,undefined
        )
    add_link_options(
            -fsanitize=address,undefined
        )
  endif()
endif()

# thanks tom
# https://thomas.trocha.com/blog/cmake--copy-files-after-build/
add_custom_command(
        TARGET ${PROJECT_NAME}  POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy
                ${CMAKE_CURRENT_BINARY_DIR}/compile_commands.json
                ${CMAKE_CURRENT_SOURCE_DIR}/../compile_commands.json)