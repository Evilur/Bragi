#pragma once

#include "util/class_traits.h"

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

    Time& operator+=(uint64_t secs) noexcept;

    friend Time operator+(const Time& time, const uint32_t secs) noexcept;

    bool operator==(const Time& other) const noexcept;

    bool operator!=(const Time& other) const noexcept;

    bool operator>(const Time& other) const noexcept;

    bool operator<(const Time& other) const noexcept;

    bool operator>=(const Time& other) const noexcept;

    bool operator<=(const Time& other) const noexcept;

protected:
    uint64_t _time;

    Time(uint64_t time) noexcept;
};

inline Time& Time::operator+=(const uint64_t secs)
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

inline Time::Time(const uint64_t time)
noexcept : _time(time) { }
