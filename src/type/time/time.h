#pragma once

#include "trait/class_traits.h"

#include <cstdint>
#include <ctime>

/**
 * A base class for monothonic (steady) and system times
 * @author Evilur <the.evilur@gmail.com>
 */
class Time {
public:
    ALLOW_COPY_ALLOW_MOVE(Time);
    virtual ~Time() noexcept = default;

    Time& operator+=(int64_t secs) noexcept;

    friend Time operator+(const Time& time, uint32_t secs) noexcept;

    bool operator==(const Time& other) const noexcept;

    bool operator!=(const Time& other) const noexcept;

    bool operator>(const Time& other) const noexcept;

    bool operator<(const Time& other) const noexcept;

    bool operator>=(const Time& other) const noexcept;

    bool operator<=(const Time& other) const noexcept;

protected:
    int64_t _time;

    Time(int64_t time) noexcept;
};

inline Time& Time::operator+=(const int64_t secs)
noexcept { _time += secs; return *this; }

inline Time operator+(const Time& time, const uint32_t secs)
noexcept { return Time(time._time + secs); }

inline bool Time::operator==(const Time& other) const
noexcept { return _time == other._time; }

inline bool Time::operator!=(const Time& other) const
noexcept { return _time != other._time; }

inline bool Time::operator>(const Time& other) const
noexcept { return _time > other._time; }

inline bool Time::operator<(const Time& other) const
noexcept { return _time < other._time; }

inline bool Time::operator>=(const Time& other) const
noexcept { return _time >= other._time; }

inline bool Time::operator<=(const Time& other) const
noexcept { return _time <= other._time; }

inline Time::Time(const int64_t time)
noexcept : _time(time) { }
