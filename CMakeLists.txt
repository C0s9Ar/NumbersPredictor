cmake_minimum_required(VERSION 3.20)
project(NumbersPredictor)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# SFML 2 (SFML 3 changed its API): take it from the system if it is installed,
# otherwise download it from GitHub and build it together with the app.
option(USE_SYSTEM_SFML "Use SFML installed in the system if there is one" ON)
if(USE_SYSTEM_SFML)
    find_package(SFML 2.5 COMPONENTS window graphics system QUIET)
endif()
if(NOT SFML_FOUND)
    message(STATUS "Downloading SFML 2.6.2 from GitHub")
    include(FetchContent)
    set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)   # static SFML: one executable, no DLLs to copy
    set(SFML_BUILD_AUDIO OFF CACHE BOOL "" FORCE)
    set(SFML_BUILD_NETWORK OFF CACHE BOOL "" FORCE)
    FetchContent_Declare(SFML
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG 2.6.2
        GIT_SHALLOW ON)
    FetchContent_MakeAvailable(SFML)
endif()
find_package(OpenMP)

file(GLOB_RECURSE SOURCES 
    src/Main.cpp
    src/Application/*.cpp
    src/NumbersClassifier/*.cpp
    src/NumbersClassifier/DataLoader/*.cpp
    src/NumbersClassifier/NeuralNetwork/*.cpp
    src/NumbersClassifier/NeuralNetwork/Matrix/*.cpp
    src/Widget/*.cpp
    src/Widget/Box/*.cpp
    src/Widget/Button/*.cpp
    src/Widget/Canvas/*.cpp
    src/Widget/Field/*.cpp
    src/Widget/Menu/*.cpp
    src/Widget/Slider/*.cpp
    src/Window/*.cpp
)

add_executable(${PROJECT_NAME} ${SOURCES})

target_link_libraries(${PROJECT_NAME} sfml-graphics sfml-window sfml-system)
if(UNIX AND NOT APPLE)
    find_package(X11 REQUIRED)
    target_link_libraries(${PROJECT_NAME} X11::X11)
endif()
if(OpenMP_CXX_FOUND)
    target_link_libraries(${PROJECT_NAME} OpenMP::OpenMP_CXX)
endif()

# Copy models, dataset and assets next to the executable
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_SOURCE_DIR}/res $<TARGET_FILE_DIR:${PROJECT_NAME}>/res)

target_include_directories(${PROJECT_NAME} PRIVATE 
    ${CMAKE_SOURCE_DIR}/src/Application
    ${CMAKE_SOURCE_DIR}/src/NumbersClassifier
    ${CMAKE_SOURCE_DIR}/src/NumbersClassifier/DataLoader
    ${CMAKE_SOURCE_DIR}/src/NumbersClassifier/NeuralNetwork
    ${CMAKE_SOURCE_DIR}/src/NumbersClassifier/NeuralNetwork/Matrix
    ${CMAKE_SOURCE_DIR}/src/Widget
    ${CMAKE_SOURCE_DIR}/src/Widget/Box
    ${CMAKE_SOURCE_DIR}/src/Widget/Button
    ${CMAKE_SOURCE_DIR}/src/Widget/Canvas
    ${CMAKE_SOURCE_DIR}/src/Widget/Field
    ${CMAKE_SOURCE_DIR}/src/Widget/Menu
    ${CMAKE_SOURCE_DIR}/src/Widget/Slider
    ${CMAKE_SOURCE_DIR}/src/Window
)

