#include "FusionLogger.h"
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>

std::string logLevelToString(LogLevel level) {
    switch (level) {
        case LogLevel::INFO:    return "INFO";
        case LogLevel::WARNING: return "WARNING";
        case LogLevel::ERROR:   return "ERROR";
        default:                return "UNKNOWN";
    }
}

static std::string currentTimeStr() {
    auto now = std::chrono::system_clock::now();
    auto time = std::chrono::system_clock::to_time_t(now);
    std::tm tm_buf;
#ifdef _WIN32
    localtime_s(&tm_buf, &time);
#else
    localtime_r(&time, &tm_buf);
#endif
    std::ostringstream oss;
    oss << std::put_time(&tm_buf, "%Y-%m-%d %H:%M:%S");
    return oss.str();
}

FusionLogger::FusionLogger(const std::string& filename) {
    if (!filename.empty()) {
        file_.open(filename, std::ios::app);
        has_file_ = file_.is_open();
    }
}

FusionLogger::~FusionLogger() {
    if (file_.is_open()) {
        file_.close();
    }
}

FusionLogger::FusionLogger(FusionLogger&& other) noexcept
    : file_(std::move(other.file_)),
      min_level_(other.min_level_),
      has_file_(other.has_file_) {
    other.has_file_ = false;
}

FusionLogger& FusionLogger::operator=(FusionLogger&& other) noexcept {
    if (this != &other) {
        if (file_.is_open()) file_.close();
        file_ = std::move(other.file_);
        min_level_ = other.min_level_;
        has_file_ = other.has_file_;
        other.has_file_ = false;
    }
    return *this;
}

void FusionLogger::log(LogLevel level, const std::string& message) {
    if (level < min_level_) return;

    std::string ts = currentTimeStr();
    std::string lvl = logLevelToString(level);
    std::string line = "[" + ts + "] [" + lvl + "] " + message;

    // 输出到控制台
    std::cout << line << "\n";

    // 输出到文件
    if (has_file_ && file_.is_open()) {
        file_ << line << "\n";
        file_.flush();
    }
}

void FusionLogger::info(const std::string& message) {
    log(LogLevel::INFO, message);
}

void FusionLogger::warning(const std::string& message) {
    log(LogLevel::WARNING, message);
}

void FusionLogger::error(const std::string& message) {
    log(LogLevel::ERROR, message);
}
