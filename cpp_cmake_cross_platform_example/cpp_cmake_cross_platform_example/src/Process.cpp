#include "Process.hpp"
#include "Logger.hpp"
#include <cstdio>
#include <array>
#include <stdexcept>

#ifdef _WIN32
  #define PIPE_OPEN  _popen
  #define PIPE_CLOSE _pclose
#else
  #define PIPE_OPEN  popen
  #define PIPE_CLOSE pclose
#endif

std::string runCommand(const std::string& command) {
    Logger::instance().log(LogLevel::INFO, "Running command: " + command);

    FILE* pipe = PIPE_OPEN(command.c_str(), "r");
    if (!pipe) {
        Logger::instance().log(LogLevel::ERROR, "popen failed");
        throw std::runtime_error("Could not open process pipe");
    }

    std::array<char, 256> buffer{};
    std::string output;

    while (std::fgets(buffer.data(), static_cast<int>(buffer.size()), pipe)) {
        output += buffer.data();
    }

    const int status = PIPE_CLOSE(pipe);
    Logger::instance().log(LogLevel::DEBUG, "Command finished, status=" +
                          std::to_string(status));
    return output;
}
