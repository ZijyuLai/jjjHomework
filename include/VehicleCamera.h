#ifndef VEHICLE_CAMERA_H
#define VEHICLE_CAMERA_H

#include "Sensor.h"

class VehicleCamera : public Sensor {
public:
    VehicleCamera(const std::string& id, const std::string& name,
                  double x, double y, double range,
                  double heading, double fov,
                  int res_w = 1920, int res_h = 1080);

    std::vector<DetectedObject> detect() override;
    std::string getType() const override { return "VehicleCamera"; }

    double getHeading() const { return heading_; }
    double getFov() const { return fov_; }
    int getResolutionWidth() const { return resolution_width_; }
    int getResolutionHeight() const { return resolution_height_; }

    void setHeading(double h) { heading_ = h; }
    void setFov(double f) { fov_ = f; }

protected:
    void print(std::ostream& os) const override;

private:
    double heading_;       // 朝向角(度)
    double fov_;           // 视场角(度)
    int resolution_width_;
    int resolution_height_;
};

#endif
