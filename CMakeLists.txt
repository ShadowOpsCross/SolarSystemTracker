cmake_minimum_required(VERSION 3.10)

project(SolarSystemTracker LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets OpenGLWidgets)

add_executable(${PROJECT_NAME}
    ${CMAKE_SOURCE_DIR}/src/main.cpp
    ${CMAKE_SOURCE_DIR}/src/solarsystemglwidget.cpp
    ${CMAKE_SOURCE_DIR}/src/solarsystemglwidget.h
    ${CMAKE_SOURCE_DIR}/src/celestialbody.cpp
    ${CMAKE_SOURCE_DIR}/src/celestialbody.h
)

target_link_libraries(${PROJECT_NAME}
    PRIVATE
        Qt6::Core    
        Qt6::Gui     
        Qt6::OpenGLWidgets
        Qt6::Widgets
        opengl32
)

if (MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE 
        /Zc:__cplusplus
        /permissive-
    )
endif()

qt_wrap_cpp(MOC_SOURCES_GL ${CMAKE_SOURCE_DIR}/src/solarsystemglwidget.h) 
target_sources(${PROJECT_NAME} PRIVATE ${MOC_SOURCES_GL})

target_compile_features(${PROJECT_NAME} PRIVATE cxx_std_17)
