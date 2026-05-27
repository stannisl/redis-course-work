#ifndef STORAGE_ENTRY_HPP
#define STORAGE_ENTRY_HPP

#include "common.hpp"
#include "key.hpp"
#include "life_timer.hpp"
#include "value.hpp"

#include <optional>

class StorageEntry {
public:
    StorageEntry();
    StorageEntry(const Key& key, const Value& value);

    const Key& get_key() const;
    const Value& get_value() const;
    void set_value(const Value& value);
    bool is_active() const;
    void mark_deleted();
    void touch();
    bool is_expired() const;
    void set_ttl(int seconds);
    void clear_ttl();
    bool has_ttl() const;
    std::optional<TimePoint> get_expire_at() const;
    TimePoint get_created_at() const;
    TimePoint get_last_access_at() const;
    void restore_timer(const std::optional<TimePoint>& expire_at);

private:
    Key key_;
    Value value_;
    TimePoint created_at_;
    TimePoint last_access_at_;
    bool active_;
    std::optional<LifeTimer> timer_;
};

#endif
