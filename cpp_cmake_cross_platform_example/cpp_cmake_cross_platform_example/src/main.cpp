#include "Logger.hpp"
#include "Process.hpp"
#include "helpers.hpp"
#include <iostream>

int main(int argc, const char* argv[]) {
    auto& logger = Logger::instance(); // Singleton
    logger.setFile("app.log");

    logger.log(LogLevel::INFO, "Application started");
    std::string command;
#ifdef _WIN32
    if (argc != 4) {
        std::cerr << "Usage: app.exe \"text with spaces\" <integer> <integer>\n";
        return 2;
    }

    try {
        const std::string text = helpers::trim(argv[1]);
        if (text.empty()) {
            throw std::invalid_argument("The text argument cannot be empty");
        }
        command = helpers::makeLoggerCommand(
            text, helpers::parseInteger(argv[2]), helpers::parseInteger(argv[3]));
    } catch (const std::invalid_argument& e) {
        std::cerr << e.what() << '\n';
        return 2;
    }
    std::cout << command << '\n';
#else
    command = "printf 'Hello from Linux\\n'";
#endif

    try {
        const auto result = runCommand(command);
        logger.log(LogLevel::INFO, "Command output:\n" + result);
    } catch (const std::exception& e) {
        logger.log(LogLevel::ERROR, e.what());
        return 1;
    }

    logger.log(LogLevel::INFO, "Application finished");
    return 0;
}
