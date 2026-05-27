#ifndef COMMON_HPP
#define COMMON_HPP

#include <chrono>
#include <cstddef>
#include <optional>
#include <string>
#include <vector>

enum class CommandType {
    SET,
    GET,
    DEL,
    EXISTS,
    EXPIRE,
    KEYS,
    CLEAR,
    SAVE,
    LOAD,
    EXIT_CMD,
    INVALID
};

enum class ResponseStatus {
    OK,
    ERROR,
    NOT_FOUND
};

using Clock = std::chrono::system_clock;
using TimePoint = std::chrono::time_point<Clock>;

#endif
