#include "storage_entry.hpp"

StorageEntry::StorageEntry()
    : key_(), value_(), created_at_(Clock::now()), last_access_at_(Clock::now()), active_(false) {}

StorageEntry::StorageEntry(const Key& key, const Value& value)
    : key_(key), value_(value), created_at_(Clock::now()), last_access_at_(Clock::now()), active_(true) {}

const Key& StorageEntry::get_key() const {
    return key_;
}

const Value& StorageEntry::get_value() const {
    return value_;
}

void StorageEntry::set_value(const Value& value) {
    value_ = value;
    touch();
}

bool StorageEntry::is_active() const {
    return active_;
}

void StorageEntry::mark_deleted() {
    active_ = false;
}

void StorageEntry::touch() {
    last_access_at_ = Clock::now();
}

bool StorageEntry::is_expired() const {
    return timer_.has_value() && timer_->is_expired();
}

void StorageEntry::set_ttl(int seconds) {
    timer_ = LifeTimer(seconds);
}

void StorageEntry::clear_ttl() {
    if (timer_.has_value()) {
        timer_->cancel();
    }
    timer_.reset();
}

bool StorageEntry::has_ttl() const {
    return timer_.has_value() && timer_->is_active();
}

std::optional<TimePoint> StorageEntry::get_expire_at() const {
    if (!timer_.has_value() || !timer_->is_active()) {
        return std::nullopt;
    }
    return timer_->get_expire_at();
}

TimePoint StorageEntry::get_created_at() const {
    return created_at_;
}

TimePoint StorageEntry::get_last_access_at() const {
    return last_access_at_;
}

void StorageEntry::restore_timer(const std::optional<TimePoint>& expire_at) {
    if (!expire_at.has_value()) {
        timer_.reset();
        return;
    }

    const auto now = Clock::now();
    if (expire_at.value() <= now) {
        timer_ = LifeTimer();
        timer_->cancel();
        return;
    }

    const auto seconds = std::chrono::duration_cast<std::chrono::seconds>(expire_at.value() - now).count();
    timer_ = LifeTimer(static_cast<int>(seconds));
}
