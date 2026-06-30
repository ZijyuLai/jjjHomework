#include "Sensor.h"
#include "VehicleCamera.h"
#include "RoadCamera.h"
#include "DetectedObject.h"
#include "FusionCenter.h"
#include "SensorFactory.h"
#include "SensorException.h"
#include "SensorContainer.h"
#include "FusionLogger.h"

#include <algorithm>
#include <fstream>
#include <functional>
#include <iomanip>
#include <iostream>
#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif
#include <limits>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

// ==================== 文件读写 ====================

void saveConfig(const std::vector<std::unique_ptr<Sensor>>& sensors,
                const std::string& filename) {
    std::ofstream ofs(filename);
    if (!ofs.is_open()) {
        throw SensorException("无法打开文件进行写入: " + filename);
    }
    ofs << "# 车路协同感知模拟系统 传感器配置\n";
    for (const auto& s : sensors) {
        if (s->getType() == "VehicleCamera") {
            auto* vc = dynamic_cast<VehicleCamera*>(s.get());
            ofs << "VehicleCamera," << vc->getId() << ","
                << vc->getName() << ","
                << vc->getX() << "," << vc->getY() << ","
                << vc->getRange() << ","
                << vc->getHeading() << "," << vc->getFov() << "\n";
        } else if (s->getType() == "RoadCamera") {
            auto* rc = dynamic_cast<RoadCamera*>(s.get());
            ofs << "RoadCamera," << rc->getId() << ","
                << rc->getName() << ","
                << rc->getX() << "," << rc->getY() << ","
                << rc->getRange() << ","
                << rc->getRoadsideId() << "," << rc->getCoveredLanes() << "\n";
        }
    }
    ofs.close();
    std::cout << "[信息] 已保存 " << sensors.size() << " 个传感器到 " << filename << "\n";
}

std::vector<std::unique_ptr<Sensor>> loadConfig(const std::string& filename) {
    std::ifstream ifs(filename);
    if (!ifs.is_open()) {
        throw SensorException("无法打开配置文件: " + filename);
    }
    std::vector<std::unique_ptr<Sensor>> sensors;
    std::string line;
    int line_no = 0;
    while (std::getline(ifs, line)) {
        ++line_no;
        if (line.empty() || line[0] == '#') continue;
        std::istringstream ss(line);
        std::string token;
        std::vector<std::string> fields;
        while (std::getline(ss, token, ',')) {
            token.erase(0, token.find_first_not_of(" \t\r\n"));
            token.erase(token.find_last_not_of(" \t\r\n") + 1);
            fields.push_back(token);
        }
        if (fields.size() < 6) {
            throw SensorException("第 " + std::to_string(line_no) +
                                  " 行字段数量不足: " + line);
        }
        const std::string& type = fields[0];
        const std::string& id = fields[1];
        const std::string& name = fields[2];
        double pos_x, pos_y, range;
        try {
            pos_x = std::stod(fields[3]);
            pos_y = std::stod(fields[4]);
            range = std::stod(fields[5]);
        } catch (const std::exception&) {
            throw SensorException("第 " + std::to_string(line_no) +
                                  " 行数值解析失败: " + line);
        }
        if (type == "VehicleCamera") {
            if (fields.size() < 8)
                throw SensorException("VehicleCamera 字段不足: 第 " +
                                      std::to_string(line_no) + " 行");
            sensors.push_back(SensorFactory::createVehicleCamera(
                id, name, pos_x, pos_y, range,
                std::stod(fields[6]), std::stod(fields[7])));
        } else if (type == "RoadCamera") {
            if (fields.size() < 8)
                throw SensorException("RoadCamera 字段不足: 第 " +
                                      std::to_string(line_no) + " 行");
            sensors.push_back(SensorFactory::createRoadCamera(
                id, name, pos_x, pos_y, range,
                fields[6], std::stoi(fields[7])));
        } else {
            throw SensorException("不识别的传感器类型: " + type);
        }
    }
    ifs.close();
    std::cout << "[信息] 已从 " << filename << " 加载 "
              << sensors.size() << " 个传感器。\n";
    return sensors;
}

// 保存融合结果到文件
void saveFusedResults(const FusionCenter& fusion, const std::string& filename) {
    const auto& objs = fusion.getFusedObjects();
    if (objs.empty()) {
        std::cout << "[信息] 融合结果为空，无法保存。\n";
        return;
    }
    std::ofstream ofs(filename);
    if (!ofs.is_open()) {
        throw SensorException("无法打开文件进行写入: " + filename);
    }
    ofs << "# 融合结果\n";
    ofs << "# object_id,type,position_x,position_y,velocity_x,velocity_y,"
        << "confidence,timestamp,sensor_source,detection_count\n";
    for (const auto& obj : objs) {
        ofs << obj.object_id << ","
            << objectTypeToString(obj.type) << ","
            << obj.position_x << "," << obj.position_y << ","
            << obj.velocity_x << "," << obj.velocity_y << ","
            << obj.confidence << "," << obj.timestamp << ","
            << obj.sensor_source << "," << obj.detection_count << "\n";
    }
    ofs.close();
    std::cout << "[信息] 已保存 " << objs.size() << " 个融合结果到 " << filename << "\n";
}

// ==================== 固定测试场景 ====================

void createFixedSensors(std::vector<std::unique_ptr<Sensor>>& sensors) {
    sensors.push_back(std::make_unique<VehicleCamera>(
        "S001", "FrontCam", 0, 0, 50, 0, 90));
    sensors.push_back(std::make_unique<RoadCamera>(
        "R001", "CrossCam", 60, 30, 35, "R1", 2));
}

std::vector<DetectedObject> createFixedDetections() {
    std::vector<DetectedObject> results;

    DetectedObject objA;
    objA.object_id = 101;
    objA.type = ObjectType::VEHICLE;
    objA.position_x = 20.0;  objA.position_y = 0.0;
    objA.velocity_x = 10.0;  objA.velocity_y = 0.0;
    objA.timestamp = 1;  objA.confidence = 0.90;
    objA.sensor_source = "S001";  objA.detection_count = 1;
    results.push_back(objA);

    DetectedObject objB1;
    objB1.object_id = 102;
    objB1.type = ObjectType::VEHICLE;
    objB1.position_x = 38.2;  objB1.position_y = 7.6;
    objB1.velocity_x = 5.0;   objB1.velocity_y = 0.0;
    objB1.timestamp = 1;  objB1.confidence = 0.85;
    objB1.sensor_source = "S001";  objB1.detection_count = 1;
    results.push_back(objB1);

    DetectedObject objB2;
    objB2.object_id = 201;
    objB2.type = ObjectType::VEHICLE;
    objB2.position_x = 38.8;  objB2.position_y = 8.1;
    objB2.velocity_x = 5.0;   objB2.velocity_y = 0.0;
    objB2.timestamp = 1;  objB2.confidence = 0.80;
    objB2.sensor_source = "R001";  objB2.detection_count = 1;
    results.push_back(objB2);

    DetectedObject objC;
    objC.object_id = 202;
    objC.type = ObjectType::PEDESTRIAN;
    objC.position_x = 58.0;  objC.position_y = 8.0;
    objC.velocity_x = 0.0;   objC.velocity_y = -1.0;
    objC.timestamp = 1;  objC.confidence = 0.88;
    objC.sensor_source = "R001";  objC.detection_count = 1;
    results.push_back(objC);

    return results;
}

void loadFixedTestScenario(std::vector<std::unique_ptr<Sensor>>& sensors,
                           FusionCenter& fusion, FusionLogger& logger) {
    sensors.clear();
    fusion.clear();

    createFixedSensors(sensors);
    fusion.setSensors(sensors);

    auto detections = createFixedDetections();
    fusion.injectDetections(detections);

    logger.info("固定测试场景已加载");
    std::cout << "[信息] 固定测试场景已加载。\n";
    std::cout << "  传感器: S001(FrontCam), R001(CrossCam)\n";
    std::cout << "  原始检测目标: " << detections.size() << " 个\n";
    std::cout << "  - 目标A(101): 仅车载可见\n";
    std::cout << "  - 目标B(102/201): 车载+路侧共同检测\n";
    std::cout << "  - 目标C(202): 仅路侧可见(超视距)\n";
}

// ==================== 主程序 ====================

void printMenu() {
    std::cout << "\n========================================\n"
              << "        车路协同感知模拟系统\n"
              << "   （车载 + 路侧传感器融合）\n"
              << "========================================\n"
              << "  1. 添加传感器（车载/路侧）\n"
              << "  2. 显示所有传感器\n"
              << "  3. 模拟传感器检测（生成目标列表）\n"
              << "  4. 执行感知融合（车路协同）\n"
              << "  5. 查看融合后的全局目标列表\n"
              << "  6. 按目标 ID 查找融合目标\n"
              << "  7. 保存/加载传感器配置\n"
              << "  8. 退出系统\n"
              << "----------------------------------------\n"
              << "  9. 保存融合结果到文件\n"
              << " 10. 传感器筛选 (感知范围>50m)\n"
              << "========================================\n";
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(65001);  // 设置控制台输出为 UTF-8
#endif
    std::vector<std::unique_ptr<Sensor>> sensors;
    FusionCenter fusion;
    FusionLogger logger("fusion_log.txt");
    bool running = true;

    logger.info("系统启动");

    while (running) {
        printMenu();
        std::cout << "请输入命令编号：";

        int cmd;
        if (!(std::cin >> cmd)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "[错误] 无效输入，请输入数字。\n";
            logger.warning("用户输入无效");
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        try {
            switch (cmd) {
                case 1: {
                    std::cout << "\n--- 添加传感器 ---\n";
                    std::cout << "传感器类型：\n"
                              << "  1. 车载摄像头（VehicleCamera）\n"
                              << "  2. 路侧摄像头（RoadCamera）\n"
                              << "请输入类型编号：";
                    int type;
                    std::cin >> type;
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

                    auto sensor = SensorFactory::create(type);
                    std::cout << sensor->getType() << " 添加成功！\n";
                    logger.info("添加传感器: " + sensor->getId() +
                                " (" + sensor->getType() + ")");
                    sensors.push_back(std::move(sensor));

                    int vc = 0, rc = 0;
                    for (const auto& s : sensors) {
                        if (s->getType() == "VehicleCamera") ++vc;
                        else if (s->getType() == "RoadCamera") ++rc;
                    }
                    std::cout << "\n当前传感器总数：" << sensors.size()
                              << "（车载：" << vc << "，路侧：" << rc << "）\n";
                    break;
                }
                case 2: {
                    if (sensors.empty()) {
                        std::cout << "[信息] 当前没有传感器。\n";
                        break;
                    }
                    std::cout << "\n========== 传感器列表 (共 "
                              << sensors.size() << " 个) ==========\n";
                    for (size_t i = 0; i < sensors.size(); ++i) {
                        std::cout << "  " << (i + 1) << ". " << *sensors[i] << "\n";
                    }
                    std::cout << "==========================================\n";
                    break;
                }
                case 3: {
                    std::cout << "\n--- 模拟传感器检测 ---\n";
                    std::cout << "请选择模式：\n"
                              << "  1. 随机模式\n"
                              << "  2. 固定测试场景模式\n"
                              << "请输入：";
                    int mode;
                    std::cin >> mode;
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

                    if (mode == 1) {
                        if (sensors.empty()) {
                            std::cout << "[警告] 当前没有传感器，请先添加传感器。\n";
                            break;
                        }
                        fusion.setSensors(sensors);
                        fusion.collectDetections();
                        logger.info("随机模式: 采集检测数据");
                        fusion.printRawDetections();
                    } else if (mode == 2) {
                        loadFixedTestScenario(sensors, fusion, logger);
                        fusion.printRawDetections();
                    } else {
                        std::cout << "[错误] 无效的模式选择。\n";
                    }
                    break;
                }
                case 4: {
                    logger.info("开始执行感知融合");
                    fusion.fuse();
                    logger.info("感知融合完成");
                    break;
                }
                case 5: {
                    fusion.printFusedObjects();
                    break;
                }
                case 6: {
                    std::cout << "请输入目标 ID：";
                    int id;
                    std::cin >> id;
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

                    const auto* obj = fusion.findObjectById(id);
                    if (obj) {
                        std::cout << "[找到] " << *obj << "\n";
                    } else {
                        std::cout << "[信息] 未找到 object_id = " << id
                                  << " 的融合目标。\n";
                    }
                    break;
                }
                case 7: {
                    std::cout << "\n--- 传感器配置 ---\n"
                              << "  1. 保存配置\n"
                              << "  2. 加载配置\n"
                              << "请选择：";
                    int sub;
                    std::cin >> sub;
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

                    if (sub == 1) {
                        std::string filename;
                        std::cout << "请输入保存文件名 (默认 sample_config.txt): ";
                        std::getline(std::cin, filename);
                        if (filename.empty()) filename = "sample_config.txt";
                        saveConfig(sensors, filename);
                        logger.info("保存传感器配置到 " + filename);
                    } else if (sub == 2) {
                        std::string filename;
                        std::cout << "请输入配置文件名 (默认 sample_config.txt): ";
                        std::getline(std::cin, filename);
                        if (filename.empty()) filename = "sample_config.txt";
                        sensors = loadConfig(filename);
                        logger.info("从 " + filename + " 加载传感器配置");
                    } else {
                        std::cout << "[错误] 无效选择。\n";
                    }
                    break;
                }
                case 8: {
                    running = false;
                    logger.info("系统退出");
                    std::cout << "系统已退出。\n";
                    break;
                }
                case 9: {
                    // 扩展: 保存融合结果
                    std::string filename;
                    std::cout << "请输入保存文件名 (默认 fused_result.txt): ";
                    std::getline(std::cin, filename);
                    if (filename.empty()) filename = "fused_result.txt";
                    saveFusedResults(fusion, filename);
                    logger.info("保存融合结果到 " + filename);
                    break;
                }
                case 10: {
                    // 扩展: 传感器筛选 (使用函数对象)
                    if (sensors.empty()) {
                        std::cout << "[信息] 当前没有传感器。\n";
                        break;
                    }
                    std::cout << "\n--- 传感器筛选 (感知范围 > 50m) ---\n";
                    std::function<bool(const Sensor&)> rangeFilter =
                        [](const Sensor& s) { return s.getRange() > 50.0; };
                    bool found = false;
                    for (const auto& s : sensors) {
                        if (rangeFilter(*s)) {
                            std::cout << "  " << *s << "\n";
                            found = true;
                        }
                    }
                    if (!found) {
                        std::cout << "  没有符合条件的传感器。\n";
                    }
                    break;
                }
                default:
                    std::cout << "[错误] 无效的命令编号。\n";
                    break;
            }
        } catch (const SensorException& e) {
            std::cout << "[异常] " << e.what() << "\n";
            logger.error(e.what());
        } catch (const std::exception& e) {
            std::cout << "[异常] 发生未知错误: " << e.what() << "\n";
            logger.error(e.what());
        }
    }

    return 0;
}
