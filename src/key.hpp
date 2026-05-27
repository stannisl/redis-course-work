#ifndef KEY_HPP
#define KEY_HPP

#include <cstddef>
#include <string>

class Key {
public:
    Key();
    explicit Key(const std::string& name);

    const std::string& get_name() const;
    std::size_t get_length() const;
    std::size_t get_hash() const;
    bool is_valid() const;
    bool equals(const Key& other) const;

private:
    std::string name_;
    std::size_t length_;
    std::size_t hash_;
    bool valid_;

    std::size_t calculate_hash() const;
};

#endif
