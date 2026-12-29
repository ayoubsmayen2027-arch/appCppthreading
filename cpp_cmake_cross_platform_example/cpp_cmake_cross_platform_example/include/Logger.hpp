#pragma once
#include <mutex>
#include <string>

enum class LogLevel { DEBUG, INFO, WARNING, ERROR };

class Logger final {
public:
    static Logger& instance();

    void log(LogLevel level, const std::string& message);
    void setFile(const std::string& path);

    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;

private:
    Logger() = default;
    std::mutex mutex_;
    std::string filePath_;
};
