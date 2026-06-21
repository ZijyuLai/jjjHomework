#ifndef ROAD_CAMERA_H
#define ROAD_CAMERA_H

#include "Sensor.h"

class RoadCamera : public Sensor {
public:
    RoadCamera(const std::string& id, const std::string& name,
               double x, double y, double range,
               const std::string& roadside_id, int covered_lanes);

    std::vector<DetectedObject> detect() override;
    std::string getType() const override { return "RoadCamera"; }

    const std::string& getRoadsideId() const { return roadside_id_; }
    int getCoveredLanes() const { return covered_lanes_; }

    void setRoadsideId(const std::string& rid) { roadside_id_ = rid; }
    void setCoveredLanes(int lanes) { covered_lanes_ = lanes; }

protected:
    void print(std::ostream& os) const override;

private:
    std::string roadside_id_;
    int covered_lanes_;
};

#endif
