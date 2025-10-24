# Libs used: imgui implot imdatepicker imgui-sfml imguifiledialog
cmake_minimum_required(VERSION 3.28)
project("imgui" LANGUAGES CXX)

set(CMAKE_PREFIX_PATH "${CMAKE_SOURCE_DIR}/thirdparty/SFML-3.0.0")
set(SFML_STATIC_LIBRARIES TRUE)
find_package(SFML 3.0.0 COMPONENTS Graphics REQUIRED)

file(GLOB IMGUI_INCLUDE "${CMAKE_SOURCE_DIR}/thirdparty/imgui/*.h")
file(GLOB IMGUI_SOURCE_FILES "${CMAKE_SOURCE_DIR}/thirdparty/imgui/*.cpp")

add_library(${PROJECT_NAME} STATIC ${IMGUI_SOURCE_FILES} ${IMGUI_INCLUDE})
target_include_directories(${PROJECT_NAME} PUBLIC "${SFML_INCLUDE}")
target_link_libraries(${PROJECT_NAME} PUBLIC SFML::Graphics)
target_compile_features(${PROJECT_NAME} PRIVATE cxx_std_17)