#pragma once

#include "rune/forward.h"
#include "rune/alloc.h"
#include "rune/memory.h"

/**
 * A simple implementation of a dynamic array with variable length
 * @author Evilur <the.evilur@gmail.com>
 */
template <typename T>
class DynamicArray final {
public:
    constexpr DynamicArray() noexcept;
    constexpr explicit DynamicArray(size_t capacity) noexcept;

    constexpr DynamicArray(const DynamicArray & other) noexcept;
    constexpr DynamicArray &operator=(const DynamicArray & other) noexcept;
    constexpr DynamicArray(DynamicArray && other) noexcept;
    constexpr DynamicArray &operator=(DynamicArray && other) noexcept;

    constexpr ~DynamicArray() noexcept;

    [[nodiscard]]
    constexpr operator T*() noexcept;

    [[nodiscard]]
    constexpr T* Data() noexcept;

    [[nodiscard]]
    constexpr size_t Size() const noexcept;

    [[nodiscard]]
    constexpr bool IsEmpty() const noexcept;

    template <typename U>
    requires std::constructible_from<T, U&&>
    constexpr void Push(U&& element) noexcept;
    constexpr void Push(const T* elements, size_t size) noexcept;

    [[nodiscard]]
    constexpr T& operator[](size_t index) noexcept;
    [[nodiscard]]
    constexpr const T& operator[](size_t index) const noexcept;

private:
    size_t m_capacity;
    size_t m_size = 0;
    T* m_array;

    constexpr void Release() noexcept;

    constexpr void Grow() noexcept;
    constexpr void Grow(size_t capacity) noexcept;
};

template <typename T>
constexpr DynamicArray<T>::DynamicArray()
noexcept : DynamicArray(8) { }

template <typename T>
constexpr DynamicArray<T>::DynamicArray(const size_t capacity) noexcept
: m_capacity(capacity), m_array(rune::malloc<T>(capacity)) { }

template <typename T>
constexpr DynamicArray<T>::DynamicArray(const DynamicArray& other)
noexcept : DynamicArray(other.m_capacity) {
    std::uninitialized_copy(
        other.m_array, other.m_array + other.m_size, m_array
    );
    m_size = other.m_size;
}

template <typename T>
constexpr DynamicArray<T>&
DynamicArray<T>::operator=(const DynamicArray& other) noexcept {
    /* Check for the self-assignment */
    if (this == &other) return *this;

    /* Call the copy constructor and return the result */
    return *this = DynamicArray(other);
}

template <typename T>
constexpr DynamicArray<T>::DynamicArray(DynamicArray&& other)
noexcept : m_capacity(other.m_capacity),
    m_size(other.m_size),
    m_array(other.m_array)
{ other.m_array = nullptr; }

template <typename T>
constexpr DynamicArray<T>&
DynamicArray<T>::operator=(DynamicArray&& other) noexcept {
    /* Check for the self-assignment */
    if (this == &other) return *this;

    /* Free the original memory */
    Release();

    /* Move the values from the other object */
    m_capacity = other.m_capacity;
    m_size = other.m_size;
    m_array = other.m_array;

    /* Null the other's value */
    other.m_array = nullptr;

    /* Return *this */
    return *this;
}

template <typename T>
constexpr DynamicArray<T>::~DynamicArray()
noexcept { Release(); }

template <typename T>
constexpr T* DynamicArray<T>::Data() noexcept { return m_array; }

template <typename T>
constexpr size_t DynamicArray<T>::Size() const
noexcept { return m_size; }

template <typename T>
constexpr bool DynamicArray<T>::IsEmpty() const
noexcept { return m_size < 1; }

template <typename T>
template <typename U>
requires std::constructible_from<T, U&&>
constexpr void DynamicArray<T>::Push(U&& element) noexcept{
    /* Check for a free space */
    if (m_size == m_capacity) Grow();

    /* Push the element to the array and increase the size */
    if constexpr (std::is_trivially_copyable_v<T>)
        m_array[m_size] = rune::forward<U>(element);
    else
        new (m_array + m_size) T(rune::forward<U>(element));

    /* Update the size */
    ++m_size;
}

template <typename T>
constexpr void DynamicArray<T>::Push(
    const T* const elements, const size_t size
) noexcept {
    /* Check for a free space */
    const size_t free_space = m_capacity - m_size;
    if (free_space < size) Grow(m_size + size);

    /* Copy elements to the array */
    if constexpr (std::is_trivially_copyable_v<T>)
        rune::memcpy(m_array + m_size, elements, size * sizeof(T));
    else {
        const T* const array_ptr = m_array + m_size;
        for (size_t i = 0; i < size; ++i)
            new (array_ptr + i) T(elements[i]);
    }

    /* Increase the size */
    m_size += size;
}

template <typename T>
constexpr T& DynamicArray<T>::operator[](const size_t index)
noexcept { return m_array[index]; }

template <typename T>
constexpr const T& DynamicArray<T>::operator[](const size_t index)
const noexcept { return m_array[index]; }

template <typename T>
constexpr DynamicArray<T>::operator T*() noexcept { return m_array; }

template <typename T>
constexpr void DynamicArray<T>::Release() noexcept {
    rune::destroy(m_array, m_size);
    rune::free(m_array, m_capacity);
}

template <typename T>
constexpr void DynamicArray<T>::Grow() noexcept {
    /* Calculate the new capacity */
    m_capacity = m_capacity < 1 ? 8 : m_capacity * 2;

    /* Create a new array with the new capacity, and update the capacity */
    m_array = rune::realloc<T>(m_array, m_capacity);
}

template <typename T>
constexpr void DynamicArray<T>::Grow(size_t capacity) noexcept {
    /* Update the capacity */
    m_capacity = capacity;

    /* Create a new array with the new capacity, and update the capacity */
    m_array = rune::realloc<T>(m_array, m_capacity);
}
