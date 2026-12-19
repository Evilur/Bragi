#pragma once

#include "base/move.h"
#include "base/new.h"

#include <cassert>
#include <cstdint>
#include <type_traits>

template <typename T>
requires (!std::is_pointer_v<T>)
class Nullable {
public:
    constexpr Nullable() noexcept = delete;
    constexpr ~Nullable() noexcept;

    constexpr Nullable(const T& value) noexcept;
    constexpr Nullable& operator=(const T& value) noexcept;
    constexpr Nullable(T&& value) noexcept;
    constexpr Nullable& operator=(T&& value) noexcept;

    constexpr Nullable(std::nullptr_t) noexcept;
    constexpr Nullable& operator=(std::nullptr_t) noexcept;

    constexpr Nullable(const Nullable& other) noexcept;
    constexpr Nullable& operator=(const Nullable& other) noexcept;
    constexpr Nullable(Nullable&& other) noexcept;
    constexpr Nullable& operator=(Nullable&& other) noexcept;

    [[nodiscard]]
    constexpr T& operator*() noexcept;
    [[nodiscard]]
    constexpr const T& operator*() const noexcept;

    [[nodiscard]]
    constexpr T* operator->() noexcept;
    [[nodiscard]]
    constexpr const T* operator->() const noexcept;

    [[nodiscard]]
    constexpr bool operator==(std::nullptr_t) const noexcept;
    [[nodiscard]]
    constexpr bool operator!=(std::nullptr_t) const noexcept;

private:
    constexpr void Construct(const T& value) noexcept;
    constexpr void Construct(T&& value) noexcept;

    constexpr void Reset() noexcept;

    [[nodiscard]]
    constexpr T* Ptr() noexcept;
    [[nodiscard]]
    constexpr const T* Ptr() const noexcept;

    alignas(T) uint8_t m_storage[sizeof(T)];
    bool m_hasValue = false;
};


template <typename T>
requires (!std::is_pointer_v<T>)
constexpr Nullable<T>::~Nullable() noexcept { Reset(); }

template <typename T>
requires (!std::is_pointer_v<T>)
constexpr Nullable<T>::Nullable(const T& value) noexcept { Construct(value); }

template <typename T>
requires (!std::is_pointer_v<T>)
constexpr Nullable<T>& Nullable<T>::operator=(const T& value)
noexcept {
    if (m_hasValue) *Ptr() = value;
    else Construct(value);
    return *this;
}

template <typename T>
requires (!std::is_pointer_v<T>)
constexpr Nullable<T>::Nullable(T&& value)
noexcept { Construct(base::move(value)); }

template <typename T>
requires (!std::is_pointer_v<T>)
constexpr Nullable<T>& Nullable<T>::operator=(T&& value)
noexcept {
    if (m_hasValue) *Ptr() = base::move(value);
    else Construct(base::move(value));
    return *this;
}

template <typename T>
requires (!std::is_pointer_v<T>)
constexpr Nullable<T>::Nullable(std::nullptr_t) noexcept { }

template <typename T>
requires (!std::is_pointer_v<T>)
constexpr Nullable<T>& Nullable<T>::operator=(std::nullptr_t)
noexcept { Reset(); return *this; }

template <typename T>
requires (!std::is_pointer_v<T>)
constexpr Nullable<T>::Nullable(const Nullable& other)
noexcept { if (other.m_hasValue) Construct(*other); }

template <typename T>
requires (!std::is_pointer_v<T>)
constexpr Nullable<T>& Nullable<T>::operator=(const Nullable& other)
noexcept {
    if (this == &other) return *this;
    if (m_hasValue) {
        if (other.m_hasValue)
            *Ptr() = *other;
        else
            Reset();
    } else {
        if (other.m_hasValue)
            Construct(*other);
    }
    return *this;
}

template <typename T>
requires (!std::is_pointer_v<T>)
constexpr Nullable<T>::Nullable(Nullable&& other)
noexcept {
    if (other.m_hasValue) {
        Construct(base::move(*other));
        other.Reset();
    }
}

template <typename T>
requires (!std::is_pointer_v<T>)
constexpr Nullable<T>& Nullable<T>::operator=(Nullable&& other)
noexcept {
    if (this == &other) return *this;
    if (m_hasValue) {
        if (other.m_hasValue) {
            *Ptr() = base::move(*other);
            other.Reset();
        } else Reset();
    } else {
        if (other.m_hasValue) {
            Construct(base::move(*other));
            other.Reset();
        }
    }
    return *this;
}

template <typename T>
requires (!std::is_pointer_v<T>)
constexpr T& Nullable<T>::operator*() noexcept {
    assert(m_hasValue && "Trying to get the value of null");
    return *Ptr();
}

template <typename T>
requires (!std::is_pointer_v<T>)
constexpr const T& Nullable<T>::operator*() const noexcept {
    assert(m_hasValue && "Trying to get the value of null");
    return *Ptr();
}

template <typename T>
requires (!std::is_pointer_v<T>)
constexpr T* Nullable<T>::operator->() noexcept {
    assert(m_hasValue && "Trying to access the null pointer");
    return Ptr();
}

template <typename T>
requires (!std::is_pointer_v<T>)
constexpr const T* Nullable<T>::operator->() const noexcept {
    assert(m_hasValue && "Trying to access the null pointer");
    return Ptr();
}

template <typename T>
requires (!std::is_pointer_v<T>)
constexpr bool Nullable<T>::operator==(std::nullptr_t) const
noexcept { return !m_hasValue; }

template <typename T>
requires (!std::is_pointer_v<T>)
constexpr bool Nullable<T>::operator!=(std::nullptr_t) const
noexcept { return m_hasValue; }

template <typename T>
requires (!std::is_pointer_v<T>)
constexpr void Nullable<T>::Construct(const T& value)
noexcept { new (m_storage) T(value); m_hasValue = true; }

template <typename T>
requires (!std::is_pointer_v<T>)
constexpr void Nullable<T>::Construct(T&& value)
noexcept { new (m_storage) T(base::move(value)); m_hasValue = true; }

template <typename T>
requires (!std::is_pointer_v<T>)
constexpr void Nullable<T>::Reset()
noexcept { if (m_hasValue) {
    if constexpr (!std::is_trivially_destructible_v<T>)
        base::destroy<T>(m_storage);
    m_hasValue = false; }
}

template <typename T>
requires (!std::is_pointer_v<T>)
constexpr T* Nullable<T>::Ptr()
noexcept { return (T*)m_storage; }

template <typename T>
requires (!std::is_pointer_v<T>)
constexpr const T* Nullable<T>::Ptr() const
noexcept { return (const T*)m_storage; }
