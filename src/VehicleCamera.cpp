#include "VehicleCamera.h"
#include <cmath>
#include <random>
#include <string>

VehicleCamera::VehicleCamera(const std::string& id, const std::string& name,
                             double x, double y, double range,
                             double heading, double fov,
                             int res_w, int res_h)
    : Sensor(id, name, x, y, range),
      heading_(heading), fov_(fov),
      resolution_width_(res_w), resolution_height_(res_h) {}

std::vector<DetectedObject> VehicleCamera::detect() {
    std::vector<DetectedObject> results;

    // 模拟生成 2~5 个目标
    std::mt19937 gen(std::hash<std::string>{}(sensor_id_) + static_cast<unsigned>(heading_));
    std::uniform_int_distribution<int> count_dist(2, 5);
    std::uniform_real_distribution<double> dist_dist(10.0, range_ - 5.0);
    std::uniform_real_distribution<double> angle_dist(-fov_ / 2.0, fov_ / 2.0);
    std::uniform_real_distribution<double> conf_dist(0.7, 0.95);
    std::uniform_int_distribution<int> type_dist(0, 3);  // 25% 行人, 75% 车辆

    int count = count_dist(gen);
    double heading_rad = heading_ * M_PI / 180.0;

    for (int i = 0; i < count; ++i) {
        DetectedObject obj;
        obj.object_id = 100 + static_cast<int>(results.size()) + 1;
        obj.type = (type_dist(gen) == 0) ? ObjectType::PEDESTRIAN : ObjectType::VEHICLE;
        obj.sensor_source = sensor_id_;
        obj.detection_count = 1;
        obj.timestamp = 1;
        obj.confidence = conf_dist(gen);

        // 在视场角范围内随机生成目标
        double angle_rad = angle_dist(gen) * M_PI / 180.0;
        double dist = dist_dist(gen);
        double global_angle = heading_rad + angle_rad;
        obj.position_x = position_x_ + dist * std::cos(global_angle);
        obj.position_y = position_y_ + dist * std::sin(global_angle);

        // 随机速度
        std::uniform_real_distribution<double> vel_dist(-3.0, 15.0);
        obj.velocity_x = vel_dist(gen);
        obj.velocity_y = vel_dist(gen);

        results.push_back(obj);
    }
    return results;
}

void VehicleCamera::print(std::ostream& os) const {
    Sensor::print(os);
    os << " Heading=" << heading_ << "deg"
       << " FOV=" << fov_ << "deg"
       << " Res=" << resolution_width_ << "x" << resolution_height_;
}
