#include "key.hpp"

#include <functional>

Key::Key() : name_(""), length_(0), hash_(0), valid_(false) {}

Key::Key(const std::string& name)
    : name_(name), length_(name.size()), hash_(calculate_hash()), valid_(!name.empty()) {}

const std::string& Key::get_name() const {
    return name_;
}

std::size_t Key::get_length() const {
    return length_;
}

std::size_t Key::get_hash() const {
    return hash_;
}

bool Key::is_valid() const {
    return valid_;
}

bool Key::equals(const Key& other) const {
    return name_ == other.name_;
}

std::size_t Key::calculate_hash() const {
    return std::hash<std::string>{}(name_);
}
