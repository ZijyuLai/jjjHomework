#ifndef DETECTED_OBJECT_H
#define DETECTED_OBJECT_H

#include <iostream>
#include <string>

enum class ObjectType { VEHICLE, PEDESTRIAN, UNKNOWN };

std::string objectTypeToString(ObjectType type);
ObjectType stringToObjectType(const std::string& str);

class DetectedObject {
public:
    int object_id;
    ObjectType type;
    double position_x, position_y;
    double velocity_x, velocity_y;
    int timestamp;
    double confidence;
    std::string sensor_source;
    int detection_count;

    DetectedObject();

    // operator==: 按 object_id 判断是否相同
    bool operator==(const DetectedObject& other) const;

    // operator+: 融合两个已关联的目标
    DetectedObject operator+(const DetectedObject& other) const;

    // operator<<: 输出目标完整信息
    friend std::ostream& operator<<(std::ostream& os, const DetectedObject& obj);
};

#endif
