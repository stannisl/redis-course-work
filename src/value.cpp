#include "value.hpp"

Value::Value() : data_(""), size_(0), last_modified_(Clock::now()) {}

Value::Value(const std::string& data)
    : data_(data), size_(data.size()), last_modified_(Clock::now()) {}

const std::string& Value::get_data() const {
    return data_;
}

void Value::set_data(const std::string& data) {
    data_ = data;
    size_ = data.size();
    last_modified_ = Clock::now();
}

std::size_t Value::get_size() const {
    return size_;
}

std::string Value::get_type() const {
    return "string";
}

TimePoint Value::get_last_modified() const {
    return last_modified_;
}
