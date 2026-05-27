#include "life_timer.hpp"

#include <chrono>

LifeTimer::LifeTimer() : created_at_(Clock::now()), expire_at_(Clock::now()), active_(false) {}

LifeTimer::LifeTimer(int seconds)
    : created_at_(Clock::now()),
      expire_at_(created_at_ + std::chrono::seconds(seconds)),
      active_(seconds > 0) {}

bool LifeTimer::is_active() const {
    return active_;
}

bool LifeTimer::is_expired() const {
    return active_ && Clock::now() >= expire_at_;
}

long long LifeTimer::get_remaining_seconds() const {
    if (!active_) {
        return -1;
    }
    return std::chrono::duration_cast<std::chrono::seconds>(expire_at_ - Clock::now()).count();
}

void LifeTimer::extend(int seconds) {
    created_at_ = Clock::now();
    expire_at_ = created_at_ + std::chrono::seconds(seconds);
    active_ = seconds > 0;
}

void LifeTimer::cancel() {
    active_ = false;
}

TimePoint LifeTimer::get_expire_at() const {
    return expire_at_;
}
