#ifndef VALUE_HPP
#define VALUE_HPP

#include "common.hpp"

#include <cstddef>
#include <string>

class Value {
public:
    Value();
    explicit Value(const std::string& data);

    const std::string& get_data() const;
    void set_data(const std::string& data);
    std::size_t get_size() const;
    std::string get_type() const;
    TimePoint get_last_modified() const;

private:
    std::string data_;
    std::size_t size_;
    TimePoint last_modified_;
};

#endif
