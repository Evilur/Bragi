#pragma once

#include "trait/class_traits.h"
#include "util/logger.h"

#include <exception>

/**
 * A base exception class
 * @author Evilur <the.evilur@gmail.com>
 */
class Exception : public std::exception {
public:
    ALLOW_COPY_ALLOW_MOVE(Exception);

    constexpr Exception() noexcept = delete;

    constexpr explicit Exception(const char* msg) noexcept;

    constexpr ~Exception() noexcept override = default;

    [[nodiscard]]
    constexpr const char* what() const noexcept override;

private:
    const char* m_mgs;
};

constexpr Exception::Exception(const char* const msg)
noexcept : m_mgs(msg) {
    if !consteval {
        ERROR_LOG("%s", msg);
    }
}

constexpr const char* Exception::what() const noexcept { return m_mgs; }
