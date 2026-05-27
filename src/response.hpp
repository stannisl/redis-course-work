#ifndef RESPONSE_HPP
#define RESPONSE_HPP

#include "common.hpp"

#include <optional>
#include <string>

class Response {
public:
    Response();
    Response(ResponseStatus status, const std::string& message,
             const std::optional<std::string>& value = std::nullopt,
             int error_code = 0);

    static Response ok(const std::string& message,
                       const std::optional<std::string>& value = std::nullopt);
    static Response error(const std::string& message, int error_code = 1);
    static Response not_found(const std::string& message);

    ResponseStatus get_status() const;
    const std::string& get_message() const;
    const std::optional<std::string>& get_value() const;
    int get_error_code() const;
    std::string to_text() const;

private:
    ResponseStatus status_;
    std::string message_;
    std::optional<std::string> value_;
    int error_code_;
    TimePoint created_at_;
};

#endif
