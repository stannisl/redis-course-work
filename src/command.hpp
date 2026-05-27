#ifndef COMMAND_HPP
#define COMMAND_HPP

#include "common.hpp"
#include "response.hpp"

#include <string>
#include <vector>

class Storage;

class Command {
public:
    Command();
    explicit Command(const std::string& raw_text);

    static Command parse(const std::string& raw_text);

    CommandType get_type() const;
    const std::vector<std::string>& get_arguments() const;
    bool is_valid() const;
    const std::string& get_raw_text() const;
    Response execute(Storage& storage) const;

private:
    CommandType type_;
    std::vector<std::string> arguments_;
    std::string raw_text_;
    bool valid_;
    std::string error_message_;

    static std::vector<std::string> split(const std::string& text);
    static std::string to_upper(std::string text);
};

#endif
