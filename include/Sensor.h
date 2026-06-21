#ifndef SENSOR_H
#define SENSOR_H

#include "DetectedObject.h"
#include <iostream>
#include <string>
#include <vector>

class Sensor {
public:
    Sensor(const std::string& id, const std::string& name,
           double x, double y, double range);
    virtual ~Sensor() = default;

    // 纯虚函数: 模拟检测
    virtual std::vector<DetectedObject> detect() = 0;

    // 虚函数: 返回传感器类型名
    virtual std::string getType() const = 0;

    // getter / setter
    const std::string& getId() const { return sensor_id_; }
    const std::string& getName() const { return name_; }
    double getX() const { return position_x_; }
    double getY() const { return position_y_; }
    double getRange() const { return range_; }

    void setId(const std::string& id) { sensor_id_ = id; }
    void setName(const std::string& name) { name_ = name; }
    void setPosition(double x, double y) { position_x_ = x; position_y_ = y; }
    void setRange(double r) { range_ = r; }

    // 静态函数: 计算两个传感器间的欧氏距离
    static double distance(const Sensor& s1, const Sensor& s2);

    // 重载 << 运算符
    friend std::ostream& operator<<(std::ostream& os, const Sensor& sensor);

protected:
    virtual void print(std::ostream& os) const;

    std::string sensor_id_;
    std::string name_;
    double position_x_;
    double position_y_;
    double range_;
};

#endif
