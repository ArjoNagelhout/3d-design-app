cmake_minimum_required(VERSION 3.31)
project(3d_design_app)

set(CMAKE_CXX_STANDARD 20)

# library
add_library(3d_design_lib
  src/App.cpp
  src/Document.cpp
  src/Image.cpp
  src/PolygonMesh.cpp
  src/Scene.cpp
)
target_link_libraries(3d_design_lib PUBLIC
  "-framework Cocoa"
  "-framework Foundation"
  "-framework AppKit"
  "-framework Metal"
  "-framework MetalKit"
)
target_include_directories(3d_design_lib PUBLIC src)
target_compile_options(3d_design_lib PUBLIC "-fobjc-arc")

# app
add_executable(3d_design_app main.mm)
target_link_libraries(3d_design_app PRIVATE 3d_design_lib)