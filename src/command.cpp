#include "command.hpp"
#include "storage.hpp"

#include <algorithm>
#include <cctype>
#include <sstream>

Command::Command() : type_(CommandType::INVALID), valid_(false) {}

Command::Command(const std::string& raw_text)
    : type_(CommandType::INVALID), raw_text_(raw_text), valid_(false) {}

Command Command::parse(const std::string& raw_text) {
    Command command(raw_text);
    const std::vector<std::string> tokens = split(raw_text);
    if (tokens.empty()) {
        command.error_message_ = "Empty command";
        return command;
    }

    const std::string name = to_upper(tokens[0]);
    command.arguments_ = std::vector<std::string>(tokens.begin() + 1, tokens.end());

    if (name == "SET") {
        command.type_ = CommandType::SET;
        command.valid_ = command.arguments_.size() >= 2;
        if (command.valid_) {
            std::string combined = command.arguments_[1];
            for (std::size_t i = 2; i < command.arguments_.size(); ++i) {
                combined += " " + command.arguments_[i];
            }
            command.arguments_.resize(2);
            command.arguments_[1] = combined;
        }
    } else if (name == "GET") {
        command.type_ = CommandType::GET;
        command.valid_ = command.arguments_.size() == 1;
    } else if (name == "DEL") {
        command.type_ = CommandType::DEL;
        command.valid_ = command.arguments_.size() == 1;
    } else if (name == "EXISTS") {
        command.type_ = CommandType::EXISTS;
        command.valid_ = command.arguments_.size() == 1;
    } else if (name == "EXPIRE") {
        command.type_ = CommandType::EXPIRE;
        command.valid_ = command.arguments_.size() == 2;
    } else if (name == "KEYS") {
        command.type_ = CommandType::KEYS;
        command.valid_ = command.arguments_.empty();
    } else if (name == "CLEAR") {
        command.type_ = CommandType::CLEAR;
        command.valid_ = command.arguments_.empty();
    } else if (name == "SAVE") {
        command.type_ = CommandType::SAVE;
        command.valid_ = command.arguments_.empty();
    } else if (name == "LOAD") {
        command.type_ = CommandType::LOAD;
        command.valid_ = command.arguments_.empty();
    } else if (name == "EXIT") {
        command.type_ = CommandType::EXIT_CMD;
        command.valid_ = command.arguments_.empty();
    } else {
        command.type_ = CommandType::INVALID;
        command.valid_ = false;
        command.error_message_ = "Unknown command";
        return command;
    }

    if (!command.valid_ && command.error_message_.empty()) {
        command.error_message_ = "Invalid number of arguments";
    }
    return command;
}

CommandType Command::get_type() const {
    return type_;
}

const std::vector<std::string>& Command::get_arguments() const {
    return arguments_;
}

bool Command::is_valid() const {
    return valid_;
}

const std::string& Command::get_raw_text() const {
    return raw_text_;
}

Response Command::execute(Storage& storage) const {
    if (!valid_) {
        return Response::error(error_message_);
    }

    switch (type_) {
        case CommandType::SET:
            return storage.set(arguments_[0], arguments_[1]);
        case CommandType::GET:
            return storage.get(arguments_[0]);
        case CommandType::DEL:
            return storage.del(arguments_[0]);
        case CommandType::EXISTS:
            return storage.exists(arguments_[0]);
        case CommandType::EXPIRE:
            try {
                return storage.expire(arguments_[0], std::stoi(arguments_[1]));
            } catch (...) {
                return Response::error("TTL must be an integer");
            }
        case CommandType::KEYS:
            return storage.keys();
        case CommandType::CLEAR:
            return storage.clear();
        case CommandType::SAVE:
            return storage.save();
        case CommandType::LOAD:
            return storage.load();
        case CommandType::EXIT_CMD:
            return Response::ok("Session closed");
        case CommandType::INVALID:
        default:
            return Response::error("Unknown command");
    }
}

std::vector<std::string> Command::split(const std::string& text) {
    std::vector<std::string> tokens;
    std::istringstream stream(text);
    std::string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

std::string Command::to_upper(std::string text) {
    std::transform(text.begin(), text.end(), text.begin(),
                   [](unsigned char ch) { return static_cast<char>(std::toupper(ch)); });
    return text;
}
