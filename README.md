# 车路协同感知模拟系统 (V2X Fusion)

《面向对象编程》课程设计项目。基于 C++17 实现的车路协同感知模拟系统，模拟车载摄像头与路侧摄像头对交通目标的检测，通过融合算法生成统一感知列表。

## 功能概述

- 传感器管理：添加/显示/保存/加载车载摄像头和路侧摄像头
- 模拟检测：随机模式或固定测试场景模式生成检测目标
- 感知融合：全局贪心策略关联 + 多源融合，体现路侧传感器对车载感知的扩展
- 运算符重载：`==`、`+`、`<<` 用于目标比较、融合、输出
- 工厂模式：SensorFactory 创建不同类型的传感器
- 异常处理：自定义 SensorException，覆盖文件读写、输入校验等场景

## 环境要求

- C++17 编译器（g++ 7+ / clang++ 5+ / MSVC 2019+）
- CMake 3.14+

## 编译与运行

```bash
# 进入项目目录
cd jjjHomework

# 创建构建目录并编译
mkdir -p build && cd build
cmake ..
make

# 运行
./v2x_fusion
```

Windows 下使用 Visual Studio 或 MinGW 编译：
```bash
mkdir build && cd build
cmake .. -G "MinGW Makefiles"
mingw32-make
v2x_fusion.exe
```

## 验收流程（固定测试场景）

按以下步骤操作即可完成验收：

1. 运行程序后输入 `3`（模拟传感器检测）
2. 选择 `2`（固定测试场景模式）
3. 查看 4 个原始检测目标：
   - 目标 A (ID=101)：仅车载可见
   - 目标 B (ID=102/201)：车载与路侧共同检测
   - 目标 C (ID=202)：仅路侧可见（超视距行人）
4. 输入 `4`（执行感知融合）→ 4 个目标融合为 3 个
5. 输入 `5` 查看融合结果

## 菜单功能

| 编号 | 功能 | 说明 |
|------|------|------|
| 1 | 添加传感器 | 工厂模式创建 VehicleCamera / RoadCamera |
| 2 | 显示所有传感器 | 列出已添加的传感器信息 |
| 3 | 模拟检测 | 随机模式 / 固定测试场景模式 |
| 4 | 执行融合 | 全局贪心关联 + 融合处理 |
| 5 | 查看融合结果 | 显示融合后的目标列表 |
| 6 | 按 ID 查找 | 在融合结果中按 object_id 查找 |
| 7 | 保存/加载配置 | CSV 格式的传感器配置文件 |
| 8 | 退出 | — |
| 9 | 保存融合结果 | 将融合结果导出到文件 |
| 10 | 传感器筛选 | 按感知范围筛选（演示函数对象） |

## 项目结构

```
jjjHomework/
├── CMakeLists.txt
├── sample_config.txt          # 示例传感器配置
├── include/
│   ├── Sensor.h               # 抽象基类
│   ├── VehicleCamera.h        # 车载摄像头
│   ├── RoadCamera.h           # 路侧摄像头
│   ├── DetectedObject.h       # 检测目标类
│   ├── FusionCenter.h         # 融合中心
│   ├── SensorFactory.h        # 工厂模式
│   ├── SensorException.h      # 自定义异常
│   ├── SensorContainer.h      # 模板容器（扩展）
│   └── FusionLogger.h         # RAII 日志模块（扩展）
└── src/
    ├── main.cpp
    ├── Sensor.cpp
    ├── VehicleCamera.cpp
    ├── RoadCamera.cpp
    ├── DetectedObject.cpp
    ├── FusionCenter.cpp
    ├── SensorFactory.cpp
    └── FusionLogger.cpp
```

## 融合规则

- 关联阈值：欧氏距离 < 1.5 米且类型一致
- 关联策略：全局贪心，按距离从小到大依次配对
- 融合规则：位置/速度取算术平均，confidence 取均值，timestamp 取最大值，detection_count 相加，sensor_source 字典序拼接
- object_id 取参与融合目标中的最小值

## 扩展功能

1. **SensorContainer\<T\>**：模板容器类，支持添加、查找、按条件排序和筛选
2. **融合结果保存**：将融合结果导出为 CSV 格式文件
3. **FusionLogger**：RAII 日志模块，支持 INFO/WARNING/ERROR 三级日志，同时输出到控制台和文件

## 注意事项

- 项目仅使用 C++ 标准库，无第三方依赖
- 检测数据为模拟生成，不涉及真实硬件或图像处理
- 固定测试场景是验收评分的主要依据
- 传感器配置文件格式为 CSV，以 `#` 开头的行为注释
