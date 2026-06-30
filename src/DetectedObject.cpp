#include "DetectedObject.h"
#include <iomanip>
#include <sstream>
#include <algorithm>
#include <cmath>
#include <vector>

std::string objectTypeToString(ObjectType type) {
    switch (type) {
        case ObjectType::VEHICLE:     return "VEHICLE";
        case ObjectType::PEDESTRIAN:  return "PEDESTRIAN";
        default:                      return "UNKNOWN";
    }
}

ObjectType stringToObjectType(const std::string& str) {
    if (str == "VEHICLE")    return ObjectType::VEHICLE;
    if (str == "PEDESTRIAN") return ObjectType::PEDESTRIAN;
    return ObjectType::UNKNOWN;
}

DetectedObject::DetectedObject()
    : object_id(0), type(ObjectType::UNKNOWN),
      position_x(0), position_y(0),
      velocity_x(0), velocity_y(0),
      timestamp(0), confidence(0),
      detection_count(1) {}

bool DetectedObject::operator==(const DetectedObject& other) const {
    return object_id == other.object_id;
}

DetectedObject DetectedObject::operator+(const DetectedObject& other) const {
    DetectedObject result;

    // object_id 取最小值
    result.object_id = std::min(object_id, other.object_id);

    // 类型相同(关联前提)
    result.type = type;

    // 位置和速度取算术平均
    result.position_x = (position_x + other.position_x) / 2.0;
    result.position_y = (position_y + other.position_y) / 2.0;
    result.velocity_x = (velocity_x + other.velocity_x) / 2.0;
    result.velocity_y = (velocity_y + other.velocity_y) / 2.0;

    // timestamp 取最大值
    result.timestamp = std::max(timestamp, other.timestamp);

    // confidence 取算术平均
    result.confidence = (confidence + other.confidence) / 2.0;

    // detection_count 相加
    result.detection_count = detection_count + other.detection_count;

    // sensor_source: 去重后字典序拼接
    std::vector<std::string> sources;
    std::istringstream ss1(sensor_source), ss2(other.sensor_source);
    std::string token;
    while (std::getline(ss1, token, '+')) sources.push_back(token);
    while (std::getline(ss2, token, '+')) {
        if (std::find(sources.begin(), sources.end(), token) == sources.end()) {
            sources.push_back(token);
        }
    }
    std::sort(sources.begin(), sources.end());
    result.sensor_source.clear();
    for (size_t i = 0; i < sources.size(); ++i) {
        if (i > 0) result.sensor_source += "+";
        result.sensor_source += sources[i];
    }

    return result;
}

std::ostream& operator<<(std::ostream& os, const DetectedObject& obj) {
    os << "ID=" << obj.object_id
       << " Type=" << objectTypeToString(obj.type)
       << " Pos=(" << std::fixed << std::setprecision(1)
       << obj.position_x << "," << obj.position_y << ")"
       << " Vel=(" << obj.velocity_x << "," << obj.velocity_y << ")"
       << " Conf=" << std::setprecision(2) << obj.confidence
       << " TS=" << obj.timestamp
       << " Src=" << obj.sensor_source
       << " Cnt=" << obj.detection_count;
    return os;
}
