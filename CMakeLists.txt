cmake_minimum_required(VERSION 3.14)
project(V2X_Fusion LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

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
