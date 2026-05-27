#include "client.hpp"

Client::Client(int id, const std::string& name, const std::string& access_level)
    : id_(id), name_(name), access_level_(access_level) {}

int Client::get_id() const {
    return id_;
}

const std::string& Client::get_name() const {
    return name_;
}

const std::string& Client::get_access_level() const {
    return access_level_;
}
