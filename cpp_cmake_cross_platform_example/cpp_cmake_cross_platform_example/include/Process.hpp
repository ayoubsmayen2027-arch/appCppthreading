#pragma once
#include <string>

// Runs a command and captures stdout. Use only trusted command strings.
// popen executes through a shell: do not concatenate untrusted input.
std::string runCommand(const std::string& command);
