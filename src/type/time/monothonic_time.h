#pragma once

#include "exception/time_exception.h"
#include "type/time/time.h"

/**
 * A simple implementation for monothonic time clocks
 * @author Evilur <the.evilur@gmail.com>
 */
class MonothonicTime final : public Time {
public:
    ALLOW_COPY_ALLOW_MOVE(MonothonicTime);

private:
    explicit MonothonicTime(uint64_t time) noexcept;

public:
    [[nodiscard]]
    static MonothonicTime Now();
};

inline MonothonicTime::MonothonicTime(const uint64_t time)
noexcept : Time(time) { }

inline MonothonicTime MonothonicTime::Now() {
    timespec time;
    if (clock_gettime(CLOCK_MONOTONIC, &time) != 0)
        throw TimeException("Failed to get the current monothonic time");
    return MonothonicTime(time.tv_sec);
}
