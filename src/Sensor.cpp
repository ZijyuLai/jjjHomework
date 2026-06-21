#include "Sensor.h"
#include <cmath>

Sensor::Sensor(const std::string& id, const std::string& name,
               double x, double y, double range)
    : sensor_id_(id), name_(name),
      position_x_(x), position_y_(y), range_(range) {}

double Sensor::distance(const Sensor& s1, const Sensor& s2) {
    double dx = s1.position_x_ - s2.position_x_;
    double dy = s1.position_y_ - s2.position_y_;
    return std::sqrt(dx * dx + dy * dy);
}

void Sensor::print(std::ostream& os) const {
    os << "[" << getType() << "]"
       << " ID=" << sensor_id_
       << " Name=" << name_
       << " Pos=(" << position_x_ << "," << position_y_ << ")"
       << " Range=" << range_;
}

std::ostream& operator<<(std::ostream& os, const Sensor& sensor) {
    sensor.print(os);
    return os;
}
