cmake_minimum_required(VERSION 3.18)
project(berda_esp CXX C)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

set(TP ${CMAKE_SOURCE_DIR}/third_party)
set(IMGUI_DIR ${TP}/imgui)
set(A64_DIR ${TP}/And64InlineHook)

set(IMGUI_SRC
  ${IMGUI_DIR}/imgui.cpp
  ${IMGUI_DIR}/imgui_draw.cpp
  ${IMGUI_DIR}/imgui_tables.cpp
  ${IMGUI_DIR}/imgui_widgets.cpp
  ${IMGUI_DIR}/backends/imgui_impl_opengl3.cpp
)

add_library(esp SHARED
  esp.cpp
  entry.cpp
  halas/halas_menu.cpp
  ${A64_DIR}/And64InlineHook.cpp
  ${IMGUI_SRC}
)
target_include_directories(esp PRIVATE
  ${A64_DIR}
  ${IMGUI_DIR}
  ${IMGUI_DIR}/backends
  ${CMAKE_SOURCE_DIR}
  ${CMAKE_SOURCE_DIR}/halas
)
target_link_libraries(esp
  android
  log
  EGL
  GLESv3
  dl
)
