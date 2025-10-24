cmake_minimum_required(VERSION 3.28)
project("simple_text_editor" LANGUAGES CXX)

add_subdirectory("${CMAKE_SOURCE_DIR}/thirdparty/imgui")
add_subdirectory("${CMAKE_SOURCE_DIR}/thirdparty/imgui/ImGuiColorTextEdit")

add_executable(${PROJECT_NAME} WIN32 "src/main.cpp" 
	"${CMAKE_SOURCE_DIR}/thirdparty/WFileDialog/wfile_dialog.h"
	"${CMAKE_SOURCE_DIR}/thirdparty/WFileDialog/wfile_dialog.cpp"
)
target_include_directories(
	${PROJECT_NAME} 
	PUBLIC 
	${SFML_INCLUDE} ${IMGUI_INCLUDE} ${IMCOLORTEXTEDITOR}
	"${CMAKE_SOURCE_DIR}/thirdparty/WFileDialog"
)
target_link_libraries(${PROJECT_NAME} PRIVATE imgui ImGuiColorTextEdit)
target_compile_features(${PROJECT_NAME} PRIVATE cxx_std_17)