#include "response.hpp"

Response::Response()
    : status_(ResponseStatus::ERROR), message_("Unknown response"), error_code_(1), created_at_(Clock::now()) {}

Response::Response(ResponseStatus status, const std::string& message,
                   const std::optional<std::string>& value, int error_code)
    : status_(status), message_(message), value_(value), error_code_(error_code), created_at_(Clock::now()) {}

Response Response::ok(const std::string& message, const std::optional<std::string>& value) {
    return Response(ResponseStatus::OK, message, value, 0);
}

Response Response::error(const std::string& message, int error_code) {
    return Response(ResponseStatus::ERROR, message, std::nullopt, error_code);
}

Response Response::not_found(const std::string& message) {
    return Response(ResponseStatus::NOT_FOUND, message, std::nullopt, 404);
}

ResponseStatus Response::get_status() const {
    return status_;
}

const std::string& Response::get_message() const {
    return message_;
}

const std::optional<std::string>& Response::get_value() const {
    return value_;
}

int Response::get_error_code() const {
    return error_code_;
}

std::string Response::to_text() const {
    switch (status_) {
        case ResponseStatus::OK:
            if (value_.has_value()) {
                return "OK: " + message_ + " -> " + value_.value();
            }
            return "OK: " + message_;
        case ResponseStatus::NOT_FOUND:
            return "NOT_FOUND: " + message_;
        case ResponseStatus::ERROR:
        default:
            return "ERROR: " + message_;
    }
}
