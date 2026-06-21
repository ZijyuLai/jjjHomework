#ifndef FUSION_CENTER_H
#define FUSION_CENTER_H

#include "Sensor.h"
#include "DetectedObject.h"
#include <memory>
#include <vector>

class FusionCenter {
public:
    // 设置传感器集合
    void setSensors(const std::vector<std::unique_ptr<Sensor>>& sensors);

    // 采集所有传感器的检测结果并缓存
    void collectDetections();

    // 对缓存的检测结果执行融合
    void fuse();

    // 输出融合结果
    void printFusedObjects() const;

    // 输出当前轮原始检测结果
    void printRawDetections() const;

    // 按 object_id 查找融合目标
    const DetectedObject* findObjectById(int id) const;

    // 注入外部检测结果 (用于固定测试场景)
    void injectDetections(const std::vector<DetectedObject>& detections);

    // 清空缓存和融合结果
    void clear();

    // 缓存是否为空
    bool hasDetections() const { return !current_detected_.empty(); }

    // 获取融合结果
    const std::vector<DetectedObject>& getFusedObjects() const { return fused_objects_; }

private:
    // 目标关联: 全局贪心策略
    // 返回配对列表, 每个元素为 {idx_a, idx_b}
    std::vector<std::pair<int, int>> associate(
        const std::vector<DetectedObject>& objects) const;

    const std::vector<std::unique_ptr<Sensor>>* sensors_ = nullptr;
    std::vector<DetectedObject> current_detected_;
    std::vector<DetectedObject> fused_objects_;
};

#endif
