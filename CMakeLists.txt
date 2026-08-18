cmake_minimum_required(VERSION 4.1)
project(GC)

set(CMAKE_CXX_STANDARD 14)

include_directories(.)

add_executable(GC
        Cara.cpp
        Cara.h
        main.cpp
        Objeto.cpp
        Objeto.h
        Vertice.cpp
        Vertice.h
        Matriz.h
        Matriz.cpp)

find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED)
find_package(GLUT REQUIRED)
find_package(OpenGL REQUIRED)

target_link_libraries(GC
        ${GLUT_LIBRARIES}
        ${OPENGL_LIBRARIES}
        OpenGL::GL
        glfw
        GLU
)
