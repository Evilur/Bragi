#pragma once

#include <cstdint>
#include <type_traits>

/**
 * Simple implementation of the smart unique pointer
 * @author Evilur <the.evilur@gmail.com>
 */
template <typename T>
class UniqPtr final {
public:
    using BaseT = std::remove_extent_t<T>;

    UniqPtr(BaseT* ptr) noexcept;

    UniqPtr(UniqPtr&& other) noexcept;

    UniqPtr& operator=(UniqPtr&& other) noexcept;

    UniqPtr(const UniqPtr&) = delete;

    UniqPtr& operator=(const UniqPtr&) = delete;

    ~UniqPtr() noexcept;

    [[nodiscard]]
    BaseT* Get() noexcept;

    [[nodiscard]]
    const BaseT* Get() const noexcept;

    [[nodiscard]]
    BaseT* const& Ref() noexcept;

    [[nodiscard]]
    const BaseT* const& Ref() const noexcept;

    [[nodiscard]]
    BaseT* Release() noexcept;

    [[nodiscard]]
    BaseT& operator*() noexcept;

    [[nodiscard]]
    const BaseT& operator*() const noexcept;

    [[nodiscard]]
    BaseT* operator->() noexcept
    requires (!std::is_array_v<T>);

    [[nodiscard]]
    const BaseT* operator->() const noexcept
    requires (!std::is_array_v<T>);

    [[nodiscard]]
    BaseT& operator[](uint64_t index) noexcept
    requires (std::is_array_v<T>);

    [[nodiscard]]
    const BaseT& operator[](uint64_t index) const noexcept
    requires (std::is_array_v<T>);

private:
    BaseT* _ptr = nullptr;
};

template<typename T>
inline UniqPtr<T>::UniqPtr(BaseT* const ptr) noexcept
    : _ptr(ptr) { }

template<typename T>
inline UniqPtr<T>::UniqPtr(UniqPtr&& other)
noexcept : _ptr(other._ptr) {
    /* Null the other pointer */
    other._ptr = nullptr;
}

template<typename T>
inline UniqPtr<T>& UniqPtr<T>::operator=(UniqPtr&& other)
noexcept {
    /* If there is the same objecto nothing */
    if (this == &other) return *this;

    /* Free the memory */
    if constexpr (std::is_array_v<T>) delete[] _ptr;
    else delete _ptr;

    /* Swap the pointers */
    _ptr = other._ptr;

    /* Null the other pointer */
    other._ptr = nullptr;
    return *this;
}

template<typename T>
inline UniqPtr<T>::~UniqPtr() noexcept {
    if constexpr (std::is_array_v<T>) delete[] _ptr;
    else delete _ptr;
}

template<typename T>
inline UniqPtr<T>::BaseT* UniqPtr<T>::Get() noexcept { return _ptr; }

template<typename T>
inline const UniqPtr<T>::BaseT* UniqPtr<T>::Get() const
noexcept { return _ptr; }

template<typename T>
inline UniqPtr<T>::BaseT* const& UniqPtr<T>::Ref()
noexcept { return _ptr; }

template<typename T>
inline const UniqPtr<T>::BaseT* const& UniqPtr<T>::Ref() const
noexcept { return _ptr; }

template<typename T>
inline UniqPtr<T>::BaseT* UniqPtr<T>::Release() noexcept {
    const BaseT* const tmp_ptr = _ptr;
    _ptr = nullptr;
    return tmp_ptr;
}

template<typename T>
inline UniqPtr<T>::BaseT& UniqPtr<T>::operator*() noexcept { return *_ptr; }

template<typename T>
inline const UniqPtr<T>::BaseT& UniqPtr<T>::operator*() const
noexcept { return *_ptr; }

template <typename T>
inline UniqPtr<T>::BaseT* UniqPtr<T>::operator->() noexcept
requires (!std::is_array_v<T>) { return _ptr; }

template <typename T>
inline const UniqPtr<T>::BaseT* UniqPtr<T>::operator->() const noexcept
requires (!std::is_array_v<T>) { return _ptr; }

template <typename T>
inline UniqPtr<T>::BaseT&
UniqPtr<T>::operator[](const uint64_t index) noexcept
requires (std::is_array_v<T>) { return _ptr[index]; }

template <typename T>
inline const UniqPtr<T>::BaseT&
UniqPtr<T>::operator[](const uint64_t index) const noexcept
requires (std::is_array_v<T>) { return _ptr[index]; }
