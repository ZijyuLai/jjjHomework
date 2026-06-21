#include "SensorFactory.h"
#include "VehicleCamera.h"
#include "RoadCamera.h"
#include "SensorException.h"
#include <iostream>
#include <limits>

std::unique_ptr<Sensor> SensorFactory::create(int type) {
    std::string id, name;
    double x, y, range;

    if (type == 1) {
        std::cout << "请输入传感器 ID：";
        std::cin >> id;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "传感器名称：";
        std::getline(std::cin, name);
        std::cout << "安装位置（坐标 x y）：";
        std::cin >> x >> y;
        std::cout << "感知范围（米）：";
        std::cin >> range;

        double heading, fov;
        std::cout << "朝向角（度）：";
        std::cin >> heading;
        std::cout << "视场角（度）：";
        std::cin >> fov;

        return std::make_unique<VehicleCamera>(id, name, x, y, range, heading, fov);
    } else if (type == 2) {
        std::cout << "请输入传感器 ID：";
        std::cin >> id;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "传感器名称：";
        std::getline(std::cin, name);
        std::cout << "安装位置（坐标 x y）：";
        std::cin >> x >> y;
        std::cout << "感知范围（米）：";
        std::cin >> range;

        std::string roadside_id;
        int lanes;
        std::cout << "路侧 ID：";
        std::cin >> roadside_id;
        std::cout << "覆盖车道数：";
        std::cin >> lanes;

        return std::make_unique<RoadCamera>(id, name, x, y, range, roadside_id, lanes);
    } else {
        throw SensorException("未知的传感器类型编号: " + std::to_string(type));
    }
}

std::unique_ptr<Sensor> SensorFactory::createVehicleCamera(
    const std::string& id, const std::string& name,
    double x, double y, double range,
    double heading, double fov) {
    return std::make_unique<VehicleCamera>(id, name, x, y, range, heading, fov);
}

std::unique_ptr<Sensor> SensorFactory::createRoadCamera(
    const std::string& id, const std::string& name,
    double x, double y, double range,
    const std::string& roadside_id, int covered_lanes) {
    return std::make_unique<RoadCamera>(id, name, x, y, range, roadside_id, covered_lanes);
}
