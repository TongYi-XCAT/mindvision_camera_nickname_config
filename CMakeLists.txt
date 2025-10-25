cmake_minimum_required(VERSION 3.22)

project(camera_config)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CXX_STANDARD 11)
set(CXX_STANDARD_REQUIRED true)

set(EXECUTABLE_OUTPUT_PATH ${PROJECT_SOURCE_DIR}/../bin)

message(STATUS "project's source directory is: ${PROJECT_SOURCE_DIR}")

add_executable(${PROJECT_NAME} ./src/main.cpp)

target_include_directories(${PROJECT_NAME} PUBLIC ${PROJECT_SOURCE_DIR}/inc)

find_package(OpenCV REQUIRED)
target_link_libraries(${PROJECT_NAME} -lMVSDK ${OpenCV_LIBS})