#include "RoadCamera.h"
#include <cmath>
#include <random>

RoadCamera::RoadCamera(const std::string& id, const std::string& name,
                       double x, double y, double range,
                       const std::string& roadside_id, int covered_lanes)
    : Sensor(id, name, x, y, range),
      roadside_id_(roadside_id), covered_lanes_(covered_lanes) {}

std::vector<DetectedObject> RoadCamera::detect() {
    std::vector<DetectedObject> results;

    // 路侧摄像头: 360°覆盖, 检测范围和目标数量可大于车载
    std::mt19937 gen(std::hash<std::string>{}(sensor_id_) + 42);
    std::uniform_int_distribution<int> count_dist(3, 7);
    std::uniform_real_distribution<double> dist_dist(5.0, range_);
    std::uniform_real_distribution<double> angle_dist(0.0, 360.0);
    std::uniform_real_distribution<double> conf_dist(0.75, 0.92);
    std::uniform_int_distribution<int> type_dist(0, 3);

    int count = count_dist(gen);

    for (int i = 0; i < count; ++i) {
        DetectedObject obj;
        obj.object_id = 200 + static_cast<int>(results.size()) + 1;
        obj.type = (type_dist(gen) == 0) ? ObjectType::PEDESTRIAN : ObjectType::VEHICLE;
        obj.sensor_source = sensor_id_;
        obj.detection_count = 1;
        obj.timestamp = 1;
        obj.confidence = conf_dist(gen);

        // 360° 范围内随机生成目标
        double angle_rad = angle_dist(gen) * M_PI / 180.0;
        double dist = dist_dist(gen);
        obj.position_x = position_x_ + dist * std::cos(angle_rad);
        obj.position_y = position_y_ + dist * std::sin(angle_rad);

        std::uniform_real_distribution<double> vel_dist(-2.0, 12.0);
        obj.velocity_x = vel_dist(gen);
        obj.velocity_y = vel_dist(gen);

        results.push_back(obj);
    }
    return results;
}

void RoadCamera::print(std::ostream& os) const {
    Sensor::print(os);
    os << " RoadsideID=" << roadside_id_
       << " Lanes=" << covered_lanes_;
}
