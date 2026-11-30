#pragma once

#include "util/class_traits.h"

#include <bit>
#include <cstdint>
#include <limits>
#include <type_traits>

/**
 * A simple wrapper for integer bitmask
 * @author Evilur <the.evilur@gmail.com>
 */
template <typename T>
class Bitmask final {
public:
    static_assert(
        std::is_integral_v<T> && !std::is_same_v<T, bool>,
        "<T> must be an integer type other than bool"
    );
    static_assert(
        std::is_unsigned_v<T>,
        "<T> must be an unsigned integer type"
    );

    ALLOW_COPY_ALLOW_MOVE(Bitmask);

    constexpr Bitmask() noexcept = default;
    constexpr Bitmask(T mask) noexcept;

    [[nodiscard]]
    constexpr T Value() const noexcept;

    [[nodiscard]]
    constexpr bool Any() const noexcept;

    [[nodiscard]]
    constexpr bool All() const noexcept;

    [[nodiscard]]
    constexpr bool None() const noexcept;

    [[nodiscard]]
    constexpr bool Get(uint8_t index) const noexcept;

    [[nodiscard]]
    constexpr uint32_t CountOnesLeft() const noexcept;

    [[nodiscard]]
    constexpr uint32_t CountOnesRight() const noexcept;

    [[nodiscard]]
    constexpr uint32_t CountZeroesLeft() const noexcept;

    [[nodiscard]]
    constexpr uint32_t CountZeroesRight() const noexcept;

    constexpr void Set(uint8_t index) noexcept;

    constexpr void Flip(uint8_t index) noexcept;

    constexpr void Flip() noexcept;

    constexpr void Clear() noexcept;

    [[nodiscard]]
    constexpr bool Contains(Bitmask other) const noexcept;

    [[nodiscard]]
    constexpr bool Intersects(Bitmask other) const noexcept;

    constexpr Bitmask& operator|=(Bitmask other) noexcept;

    constexpr Bitmask& operator&=(Bitmask other) noexcept;

    constexpr Bitmask& operator^=(Bitmask other) noexcept;

    friend constexpr Bitmask operator~(const Bitmask mask)
    noexcept { return ~mask._mask; }

    friend constexpr Bitmask operator|(const Bitmask x1, const Bitmask x2)
    noexcept { return x1._mask | x2._mask; }

    friend constexpr Bitmask operator&(const Bitmask x1, const Bitmask x2)
    noexcept { return x1._mask & x2._mask; }

    friend constexpr Bitmask operator^(const Bitmask x1, const Bitmask x2)
    noexcept { return x1._mask ^ x2._mask; }

    friend constexpr bool operator==(const Bitmask x1, const Bitmask x2)
    noexcept { return x1._mask == x2._mask; }

    friend constexpr bool operator!=(const Bitmask x1, const Bitmask x2)
    noexcept { return x1._mask != x2._mask; }

    constexpr explicit operator bool() const noexcept;

private:
    T _mask;
};

template <typename T>
inline constexpr Bitmask<T>::Bitmask(const T mask) noexcept : _mask(mask) { }

template <typename T>
inline constexpr T Bitmask<T>::Value() const noexcept { return _mask; }

template <typename T>
inline constexpr bool Bitmask<T>::Any() const noexcept { return _mask > 0u; }

template <typename T>
inline constexpr bool Bitmask<T>::All() const
noexcept { return _mask == std::numeric_limits<T>::max(); }

template <typename T>
inline constexpr bool Bitmask<T>::None() const noexcept { return _mask == 0u; }

template <typename T>
inline constexpr bool Bitmask<T>::Get(const uint8_t index) const
noexcept { return (_mask & (1u << index)) > 0; }

template <typename T>
inline constexpr uint32_t Bitmask<T>::CountOnesLeft() const
noexcept { return (uint32_t)std::countl_one(_mask); }

template <typename T>
inline constexpr uint32_t Bitmask<T>::CountOnesRight() const
noexcept { return (uint32_t)std::countr_one(_mask); }

template <typename T>
inline constexpr uint32_t Bitmask<T>::CountZeroesLeft() const
noexcept { return (uint32_t)std::countl_zero(_mask); }

template <typename T>
inline constexpr uint32_t Bitmask<T>::CountZeroesRight() const
noexcept { return (uint32_t)std::countr_zero(_mask); }

template <typename T>
inline constexpr void Bitmask<T>::Set(const uint8_t index)
noexcept { _mask |= (1u << index); }

template <typename T>
inline constexpr void Bitmask<T>::Flip(const uint8_t index)
noexcept { _mask ^= (1u << index); }

template <typename T>
inline constexpr void Bitmask<T>::Flip()
noexcept { _mask = ~_mask ; }

template <typename T>
inline constexpr void Bitmask<T>::Clear()
noexcept { _mask = 0u; }

template <typename T>
inline constexpr bool Bitmask<T>::Contains(const Bitmask other) const
noexcept { return (_mask & other._mask) == other._mask; }

template <typename T>
inline constexpr bool Bitmask<T>::Intersects(const Bitmask other) const
noexcept { return (_mask & other._mask) != 0; }

template <typename T>
inline constexpr Bitmask<T>&
Bitmask<T>::operator|=(const Bitmask other)
noexcept { _mask |= other._mask; return *this; }

template <typename T>
inline constexpr Bitmask<T>&
Bitmask<T>::operator&=(const Bitmask other)
noexcept { _mask &= other._mask; return *this; }

template <typename T>
inline constexpr Bitmask<T>&
Bitmask<T>::operator^=(const Bitmask other)
noexcept { _mask ^= other._mask; return *this; }

template <typename T>
constexpr Bitmask<T>::operator bool() const
noexcept { return _mask > 0; }
