#ifndef FUSION_LOGGER_H
#define FUSION_LOGGER_H

#include <fstream>
#include <iostream>
#include <string>

// 日志级别
enum class LogLevel { INFO, WARNING, ERROR };

std::string logLevelToString(LogLevel level);

// RAII 日志模块
class FusionLogger {
public:
    // 构造时打开日志文件, 析构时自动关闭
    explicit FusionLogger(const std::string& filename = "");
    ~FusionLogger();

    // 禁止拷贝, 允许移动
    FusionLogger(const FusionLogger&) = delete;
    FusionLogger& operator=(const FusionLogger&) = delete;
    FusionLogger(FusionLogger&& other) noexcept;
    FusionLogger& operator=(FusionLogger&& other) noexcept;

    // 写入日志
    void log(LogLevel level, const std::string& message);

    // 便捷方法
    void info(const std::string& message);
    void warning(const std::string& message);
    void error(const std::string& message);

    // 设置最低日志级别
    void setLevel(LogLevel level) { min_level_ = level; }

private:
    std::ofstream file_;
    LogLevel min_level_ = LogLevel::INFO;
    bool has_file_ = false;
};

#endif
