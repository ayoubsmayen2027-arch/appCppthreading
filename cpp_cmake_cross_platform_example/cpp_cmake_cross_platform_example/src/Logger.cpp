#include "Logger.hpp"
#include <chrono>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>

Logger& Logger::instance() {
    static Logger logger; // Thread-safe initialization since C++11
    return logger;
}

void Logger::setFile(const std::string& path) {
    std::lock_guard<std::mutex> lock(mutex_);
    filePath_ = path;
}

void Logger::log(LogLevel level, const std::string& message) {
    std::lock_guard<std::mutex> lock(mutex_);

    const char* label = "INFO";
    switch (level) {
        case LogLevel::DEBUG:   label = "DEBUG"; break;
        case LogLevel::INFO:    label = "INFO"; break;
        case LogLevel::WARNING: label = "WARNING"; break;
        case LogLevel::ERROR:   label = "ERROR"; break;
    }

    const auto now = std::chrono::system_clock::to_time_t(
        std::chrono::system_clock::now());

    std::tm tm{};
#ifdef _WIN32
    localtime_s(&tm, &now);
#else
    localtime_r(&now, &tm);
#endif

    std::ostringstream line;
    line << std::put_time(&tm, "%Y-%m-%d %H:%M:%S")
         << " [" << label << "] " << message;

    std::cout << line.str() << '\n';

    if (!filePath_.empty()) {
        std::ofstream out(filePath_, std::ios::app);
        if (out) out << line.str() << '\n';
    }
}
