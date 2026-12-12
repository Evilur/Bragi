#pragma once

#include "rune/memory.h"
#include "rune/new.h"
#include "type/array.h"

/**
 * A simple implementation of a dynamic array with variable length
 * @author Evilur <the.evilur@gmail.com>
 */
template <typename T>
class DynamicArray final : private Array<T> {
public:
    constexpr DynamicArray() noexcept;
    constexpr explicit DynamicArray(size_t capacity) noexcept = default;

    constexpr DynamicArray(const DynamicArray & other) noexcept = default;
    constexpr DynamicArray &operator=(const DynamicArray & other)
    noexcept = default;

    constexpr DynamicArray(DynamicArray && other) noexcept = default;
    constexpr DynamicArray &operator=(DynamicArray && other)
    noexcept = default;

    constexpr ~DynamicArray() noexcept = default;

    constexpr void Push(T&& element) noexcept final;
    constexpr void Push(const T& element) noexcept final;
    constexpr void Push(const T* elements, size_t size) noexcept final;

private:
    constexpr void Expand(size_t new_capacity) noexcept;
};

template <typename T>
constexpr DynamicArray<T>::DynamicArray()
noexcept : Array<T>(8) { }

template <typename T>
constexpr void DynamicArray<T>::Push(T&& element) noexcept {
    /* Check for a free space */
    if (this->Size() == this->_capacity) Expand(this->m_capacity * 2);

    /* Call for a basic type */
    Array<T>::Push(rune::move(element));
}

template <typename T>
constexpr void DynamicArray<T>::Push(const T& element) noexcept {
    /* Check for a free space */
    if (this->Size() == this->m_capacity) Expand(this->m_capacity * 2);

    /* Call for a basic type */
    Array<T>::Push(element);
}

template <typename T>
constexpr void DynamicArray<T>::Push(
    const T* const elements, const size_t size
) noexcept {
    /* Check for a free space */
    const size_t min_capacity = this->Size() + size;
    if (this->m_capacity < min_capacity) {
        size_t new_capacity = this->m_capacity * 2;
        while (new_capacity < min_capacity) new_capacity *= 2;
        Expand(new_capacity);
    }

    /* Call for a basic type */
    Array<T>::Push(elements, size);
}

template <typename T>
constexpr void DynamicArray<T>::Expand(size_t new_capacity) noexcept {
    /* Check for the new capacity */
    assert(new_capacity > this->m_capacity);

    /* Create a new array with the new capacity, and update the capacity */
    if (!rune::mexpand(this->m_array, this->m_capacity, new_capacity)) {
        /* If we can't expand in-place, create a new buffer */
        T* const new_array = rune::malloc<T>(new_capacity);

        /* Copy the objects */
        if constexpr (std::is_trivially_copyable_v<T>)
            rune::memcpy(new_array, this->m_array, sizeof(T) * this->Size());
        else
            rune::copy(new_array, this->m_array, this->Size());

        /* Destroy all the old objects and free the old memory */
        this->Destroy();
        this->Free();

        /* Set the new buffer */
        this->m_array = this->new_array;
    }

    /* Update the capacity */
    this->m_capacity = new_capacity;
}
