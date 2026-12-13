#pragma once

#include "base/new.h"
#include <type_traits>

/**
 * Simple implementation of the smart unique pointer
 * @author Evilur <the.evilur@gmail.com>
 */
template <typename T>
requires (!std::is_array_v<T>)
class UniqPtr final {
public:
    constexpr UniqPtr(T* ptr) noexcept;

    constexpr UniqPtr(UniqPtr&& other) noexcept;

    constexpr UniqPtr& operator=(UniqPtr&& other) noexcept;

    constexpr UniqPtr(const UniqPtr&) noexcept = delete;

    constexpr UniqPtr& operator=(const UniqPtr&) noexcept = delete;

    constexpr ~UniqPtr() noexcept;

    [[nodiscard]]
    constexpr T* Get() noexcept;

    [[nodiscard]]
    constexpr const T* Get() const noexcept;

    [[nodiscard]]
    constexpr T* const& Ref() noexcept;

    [[nodiscard]]
    constexpr const T* const& Ref() const noexcept;

    [[nodiscard]]
    constexpr T* Release() noexcept;

    [[nodiscard]]
    constexpr T& operator*() noexcept;

    [[nodiscard]]
    constexpr const T& operator*() const noexcept;

    [[nodiscard]]
    constexpr T* operator->() noexcept;

    [[nodiscard]]
    constexpr const T* operator->() const noexcept;

private:
    T* m_ptr = nullptr;
};

template<typename T>
requires (!std::is_array_v<T>)
constexpr UniqPtr<T>::UniqPtr(T* const ptr) noexcept
    : m_ptr(ptr) { }

template<typename T>
requires (!std::is_array_v<T>)
constexpr UniqPtr<T>::UniqPtr(UniqPtr&& other)
noexcept : m_ptr(other.m_ptr) {
    /* Null the other pointer */
    other.m_ptr = nullptr;
}

template<typename T>
requires (!std::is_array_v<T>)
constexpr UniqPtr<T>& UniqPtr<T>::operator=(UniqPtr&& other)
noexcept {
    /* If there is the same objecto nothing */
    if (this == &other) return *this;

    /* Free the memory */
    if constexpr (std::is_array_v<T>) delete[] m_ptr;
    else delete m_ptr;

    /* Swap the pointers */
    m_ptr = other.m_ptr;

    /* Null the other pointer */
    other.m_ptr = nullptr;
    return *this;
}

template<typename T>
requires (!std::is_array_v<T>)
constexpr UniqPtr<T>::~UniqPtr() noexcept {
    base::destroy<T>(m_ptr);
    base::free<T>(m_ptr);
}

template<typename T>
requires (!std::is_array_v<T>)
constexpr T* UniqPtr<T>::Get() noexcept { return m_ptr; }

template<typename T>
requires (!std::is_array_v<T>)
constexpr const T* UniqPtr<T>::Get() const
noexcept { return m_ptr; }

template<typename T>
requires (!std::is_array_v<T>)
constexpr T* const& UniqPtr<T>::Ref()
noexcept { return m_ptr; }

template<typename T>
requires (!std::is_array_v<T>)
constexpr const T* const& UniqPtr<T>::Ref() const
noexcept { return m_ptr; }

template<typename T>
requires (!std::is_array_v<T>)
constexpr T* UniqPtr<T>::Release() noexcept {
    const T* const tmp_ptr = m_ptr;
    m_ptr = nullptr;
    return tmp_ptr;
}

template<typename T>
requires (!std::is_array_v<T>)
constexpr T& UniqPtr<T>::operator*()
noexcept { return *m_ptr; }

template<typename T>
requires (!std::is_array_v<T>)
constexpr const T& UniqPtr<T>::operator*() const
noexcept { return *m_ptr; }
