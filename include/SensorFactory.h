#ifndef SENSOR_FACTORY_H
#define SENSOR_FACTORY_H

#include "Sensor.h"
#include <memory>

class SensorFactory {
public:
    // 简单工厂: 交互式创建传感器
    // type 1 = VehicleCamera, type 2 = RoadCamera
    static std::unique_ptr<Sensor> create(int type);

    // 根据类型字符串和参数创建传感器 (用于文件加载)
    static std::unique_ptr<Sensor> createVehicleCamera(
        const std::string& id, const std::string& name,
        double x, double y, double range,
        double heading, double fov);

    static std::unique_ptr<Sensor> createRoadCamera(
        const std::string& id, const std::string& name,
        double x, double y, double range,
        const std::string& roadside_id, int covered_lanes);
};

#endif
