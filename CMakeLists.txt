cmake_minimum_required(VERSION 3.14)
project(V2X_Fusion LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# MSVC 需要 /utf-8 处理 UTF-8 源文件, _USE_MATH_DEFINES 启用 M_PI
if(MSVC)
    add_compile_options(/utf-8)
    add_compile_definitions(_USE_MATH_DEFINES)
endif()

add_executable(v2x_fusion
    src/main.cpp
    src/Sensor.cpp
    src/VehicleCamera.cpp
    src/RoadCamera.cpp
    src/DetectedObject.cpp
    src/FusionCenter.cpp
    src/SensorFactory.cpp
    src/FusionLogger.cpp
)

target_include_directories(v2x_fusion PRIVATE include)
