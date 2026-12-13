#pragma once

#include "trait/class_traits.h"
#include "util/logger.h"

#include <exception>

#define EXCEPTION_COMMON_CONTSTRUCT(T)                                        \
T(const char* const msg)                                                      \
noexcept : Exception(msg) { }

/**
 * A base exception class
 * @author Evilur <the.evilur@gmail.com>
 */
class Exception : public std::exception {
public:
    ALLOW_COPY_ALLOW_MOVE(Exception);

    Exception() noexcept = delete;

    Exception(const char* msg) noexcept;

    virtual ~Exception() noexcept = default;

    [[nodiscard]]
    const char* what() const noexcept override;

private:
    const char* _msg;
};

inline Exception::Exception(const char* const msg)
noexcept : _msg(msg) { ERROR_LOG("%s", msg); }

inline const char* Exception::what() const noexcept { return _msg; }
