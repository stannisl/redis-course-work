#ifndef EVICTION_POLICY_HPP
#define EVICTION_POLICY_HPP

#include <optional>
#include <string>

class Storage;

class EvictionPolicy {
public:
    virtual ~EvictionPolicy() = default;
    virtual std::optional<std::string> select_key_for_eviction(const Storage& storage) const = 0;
    virtual std::string get_name() const = 0;
};

class LRUEvictionPolicy : public EvictionPolicy {
public:
    std::optional<std::string> select_key_for_eviction(const Storage& storage) const override;
    std::string get_name() const override;
};

#endif
