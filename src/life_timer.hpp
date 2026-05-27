#ifndef LIFE_TIMER_HPP
#define LIFE_TIMER_HPP

#include "common.hpp"

class LifeTimer {
public:
    LifeTimer();
    explicit LifeTimer(int seconds);

    bool is_active() const;
    bool is_expired() const;
    long long get_remaining_seconds() const;
    void extend(int seconds);
    void cancel();
    TimePoint get_expire_at() const;

private:
    TimePoint created_at_;
    TimePoint expire_at_;
    bool active_;
};

#endif
