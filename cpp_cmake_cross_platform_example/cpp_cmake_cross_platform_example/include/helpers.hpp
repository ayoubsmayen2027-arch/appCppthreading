#pragma once

#include <sstream>
#include <stdexcept>
#include <string>

namespace helpers {

inline std::string trimLeft(const std::string& value) {
    const std::string whitespace = " \t\n\r\f\v";
    const std::size_t first = value.find_first_not_of(whitespace);
    if (first == std::string::npos) {
        return std::string();
    }
    return value.substr(first);
}

inline std::string trimRight(const std::string& value) {
    const std::string whitespace = " \t\n\r\f\v";
    const std::size_t last = value.find_last_not_of(whitespace);
    if (last == std::string::npos) {
        return std::string();
    }
    return value.substr(0, last + 1);
}

inline std::string trim(const std::string& value) {
    return trimRight(trimLeft(value));
}

inline int parseInteger(const char* value) {
    std::istringstream input(value);
    int result = 0;
    char extra = '\0';

    if (!(input >> result) || (input >> extra)) {
        throw std::invalid_argument("Expected an integer argument");
    }
    return result;
}

inline std::string makeLoggerCommand(const std::string& text, int first,
                                     int second) {
    if (text.find_first_of("\"%!\r\n") != std::string::npos) {
        throw std::invalid_argument(
            "The text argument contains characters not supported by the command shell");
    }

    std::ostringstream command;
    command << "LoggerApp.exe \"" << text << "\" " << first << " " << second;
    return trim(command.str());
}

} // namespace helpers
