#include "FusionCenter.h"
#include "SensorException.h"
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <set>

void FusionCenter::setSensors(const std::vector<std::unique_ptr<Sensor>>& sensors) {
    sensors_ = &sensors;
}

void FusionCenter::collectDetections() {
    current_detected_.clear();
    if (!sensors_ || sensors_->empty()) {
        std::cout << "[警告] 当前没有传感器，请先添加传感器。\n";
        return;
    }
    for (const auto& sensor : *sensors_) {
        auto detections = sensor->detect();
        current_detected_.insert(current_detected_.end(),
                                 detections.begin(), detections.end());
    }
    std::cout << "[信息] 已采集 " << current_detected_.size()
              << " 个原始检测目标。\n";
}

void FusionCenter::fuse() {
    if (current_detected_.empty()) {
        std::cout << "[警告] 当前无检测结果缓存，请先执行模拟检测。\n";
        return;
    }

    fused_objects_.clear();

    // 目标关联: 全局贪心策略
    auto pairs = associate(current_detected_);

    // 标记已关联的目标索引
    std::set<int> paired_indices;
    for (const auto& p : pairs) {
        paired_indices.insert(p.first);
        paired_indices.insert(p.second);
    }

    // 处理关联对: 使用 operator+ 融合
    for (const auto& p : pairs) {
        fused_objects_.push_back(
            current_detected_[p.first] + current_detected_[p.second]);
    }

    // 未关联的目标直接加入融合列表
    for (int i = 0; i < static_cast<int>(current_detected_.size()); ++i) {
        if (paired_indices.find(i) == paired_indices.end()) {
            fused_objects_.push_back(current_detected_[i]);
        }
    }

    // 按 object_id 排序
    std::sort(fused_objects_.begin(), fused_objects_.end(),
              [](const DetectedObject& a, const DetectedObject& b) {
                  return a.object_id < b.object_id;
              });

    std::cout << "[信息] 融合完成。"
              << "原始目标 " << current_detected_.size() << " 个，"
              << "融合后目标 " << fused_objects_.size() << " 个。\n";
}

std::vector<std::pair<int, int>> FusionCenter::associate(
    const std::vector<DetectedObject>& objects) const {

    const double threshold = 1.5;  // 关联阈值(米)

    // 计算所有候选配对的距离
    struct Candidate {
        int idx_a;
        int idx_b;
        double dist;
    };
    std::vector<Candidate> candidates;

    for (int i = 0; i < static_cast<int>(objects.size()); ++i) {
        for (int j = i + 1; j < static_cast<int>(objects.size()); ++j) {
            // 关联条件: 类型一致 + 不同传感器 + 距离 < 阈值
            if (objects[i].type != objects[j].type) continue;
            if (objects[i].sensor_source == objects[j].sensor_source) continue;

            double dx = objects[i].position_x - objects[j].position_x;
            double dy = objects[i].position_y - objects[j].position_y;
            double dist = std::sqrt(dx * dx + dy * dy);

            if (dist < threshold) {
                candidates.push_back({i, j, dist});
            }
        }
    }

    // 按距离从小到大排序, 距离相同则按 object_id 较小者优先
    std::sort(candidates.begin(), candidates.end(),
              [&objects](const Candidate& a, const Candidate& b) {
                  if (std::abs(a.dist - b.dist) > 1e-9)
                      return a.dist < b.dist;
                  int id_a = std::min(objects[a.idx_a].object_id,
                                      objects[a.idx_b].object_id);
                  int id_b = std::min(objects[b.idx_a].object_id,
                                      objects[b.idx_b].object_id);
                  return id_a < id_b;
              });

    // 全局贪心: 按距离从小到大依次配对, 每个目标最多参与一次关联
    std::set<int> used;
    std::vector<std::pair<int, int>> pairs;

    for (const auto& c : candidates) {
        if (used.count(c.idx_a) || used.count(c.idx_b)) continue;
        pairs.push_back({c.idx_a, c.idx_b});
        used.insert(c.idx_a);
        used.insert(c.idx_b);
    }

    return pairs;
}

void FusionCenter::printFusedObjects() const {
    if (fused_objects_.empty()) {
        std::cout << "[信息] 融合结果为空，请先执行感知融合。\n";
        return;
    }
    std::cout << "\n========== 融合结果 (共 " << fused_objects_.size()
              << " 个目标) ==========\n";
    for (const auto& obj : fused_objects_) {
        std::cout << "  " << obj << "\n";
    }
    std::cout << "==========================================\n";
}

void FusionCenter::printRawDetections() const {
    if (current_detected_.empty()) {
        std::cout << "[信息] 当前无原始检测结果。\n";
        return;
    }
    std::cout << "\n========== 原始检测结果 (共 " << current_detected_.size()
              << " 个目标) ==========\n";
    for (const auto& obj : current_detected_) {
        std::cout << "  " << obj << "\n";
    }
    std::cout << "==============================================\n";
}

const DetectedObject* FusionCenter::findObjectById(int id) const {
    for (const auto& obj : fused_objects_) {
        if (obj.object_id == id) return &obj;
    }
    return nullptr;
}

void FusionCenter::injectDetections(const std::vector<DetectedObject>& detections) {
    current_detected_ = detections;
    fused_objects_.clear();
}

void FusionCenter::clear() {
    current_detected_.clear();
    fused_objects_.clear();
}
