#ifndef SENSOR_EXCEPTION_H
#define SENSOR_EXCEPTION_H

#include <exception>
#include <string>

class SensorException : public std::exception {
public:
    explicit SensorException(const std::string& msg) : message_(msg) {}
    const char* what() const noexcept override { return message_.c_str(); }

private:
    std::string message_;
};

#endif
