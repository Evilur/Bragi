#pragma once

#include "rune/memory.h"
#include "rune/move.h"
#include "rune/new.h"

/**
 * A simple implementation of a dynamic array
 * @author Evilur <the.evilur@gmail.com>
 */
template <typename T>
class Array {
public:
    constexpr explicit Array(size_t capacity) noexcept;

    constexpr Array(const Array& other) noexcept;
    constexpr Array &operator=(const Array& other) noexcept;
    constexpr Array(Array&& other) noexcept;
    constexpr Array &operator=(Array&& other) noexcept;

    virtual constexpr ~Array() noexcept;

    [[nodiscard]]
    constexpr T* Data() noexcept;

    [[nodiscard]]
    constexpr size_t Size() const noexcept;

    [[nodiscard]]
    constexpr bool IsEmpty() const noexcept;

    virtual constexpr void Push(T&& element) noexcept;
    virtual constexpr void Push(const T& element) noexcept;
    virtual constexpr void Push(const T* elements, size_t size) noexcept;

    [[nodiscard]]
    constexpr T& operator[](size_t index) noexcept;
    [[nodiscard]]
    constexpr const T& operator[](size_t index) const noexcept;

protected:
    T* m_array;
    size_t m_capacity;

    constexpr void Destroy() noexcept;

    constexpr void Free() noexcept;

private:
    size_t m_size = 0;
};

template <typename T>
constexpr Array<T>::Array(const size_t capacity) noexcept
: m_array(rune::malloc<T>(capacity)), m_capacity(capacity)
{ assert(capacity > 0); }

template <typename T>
constexpr Array<T>::Array(const Array& other)
noexcept : Array(other.m_capacity) {
    if constexpr (std::is_trivially_copyable_v<T>)
        rune::memcpy(m_array, other.m_array, sizeof(T) * other.m_size);
    else
        rune::uninitialized_copy(m_array, other.m_array, other.m_size);

    m_size = other.m_size;
}

template <typename T>
constexpr Array<T>&
Array<T>::operator=(const Array& other) noexcept {
    /* Check for the self-assignment */
    if (this == &other) return *this;

    /* Destroy all the objects */
    Destroy();

    /* Move the values from the other object */
    m_size = other.m_size;

    /* Update the buffer size */
    if (other.m_capacity != m_capacity) {
        /* Resize the buffer */
        if (other.m_capacity < m_capacity) {
            rune::mshrink(m_array, m_capacity, other.m_capacity);
        } else {
            if (!rune::mexpand(m_array, m_capacity, other.m_capacity)) {
                Free();
                m_array = rune::malloc<T>(other.m_capacity);
            }
        }

        /* Update the capacity value */
        m_capacity = other.m_capacity;
    }

    /* Copy the objects */
    if constexpr (std::is_trivially_copyable_v<T>)
        rune::memcpy(m_array, other.m_array, sizeof(T) * m_size);
    else
        rune::uninitialized_copy(m_array, other.m_array, m_size);

    /* Return the reference to this */
    return *this;
}

template <typename T>
constexpr Array<T>::Array(Array&& other)
noexcept : m_capacity(other.m_capacity),
    m_size(other.m_size),
    m_array(other.m_array) { other.m_array = nullptr; }

template <typename T>
constexpr Array<T>&
Array<T>::operator=(Array&& other) noexcept {
    /* Check for the self-assignment */
    if (this == &other) return *this;

    /* Destory all the objects and free the original memory */
    Destroy();
    Free();

    /* Move the values from the other object */
    m_capacity = other.m_capacity;
    m_size = other.m_size;
    m_array = other.m_array;

    /* Null the other's pointer */
    other.m_array = nullptr;

    /* Return the reference to this */
    return *this;
}

template <typename T>
constexpr Array<T>::~Array()
noexcept { Destroy(); Free(); }

template <typename T>
constexpr T* Array<T>::Data() noexcept { return m_array; }

template <typename T>
constexpr size_t Array<T>::Size() const
noexcept { return m_size; }

template <typename T>
constexpr bool Array<T>::IsEmpty() const
noexcept { return m_size < 1; }

template <typename T>
constexpr void Array<T>::Push(T&& element) noexcept {
    /* Check for a free space */
    assert(m_size < m_capacity);

    /* Push the element to the array and increase the size */
    if constexpr (std::is_trivially_copyable_v<T>)
        m_array[m_size] = rune::move(element);
    else
        ::new (m_array + m_size) T(rune::move(element));

    /* Update the size */
    ++m_size;
}

template <typename T>
constexpr void Array<T>::Push(const T& element) noexcept {
    /* Check for a free space */
    assert(m_size < m_capacity);

    /* Push the element to the array and increase the size */
    if constexpr (std::is_trivially_copyable_v<T>)
        m_array[m_size] = element;
    else
        ::new (m_array + m_size) T(element);

    /* Update the size */
    ++m_size;
}

template <typename T>
constexpr void Array<T>::Push(
    const T* const elements, const size_t size
) noexcept {
    /* Check for a free space */
    assert(m_capacity - m_size >= size);

    /* Copy elements to the array */
    if constexpr (std::is_trivially_copyable_v<T>)
        rune::memcpy(m_array + m_size, elements, size * sizeof(T));
    else
        rune::uninitialized_copy(m_array + m_size, elements, size);

    /* Increase the size */
    m_size += size;
}

template <typename T>
constexpr T& Array<T>::operator[](const size_t index)
noexcept { return m_array[index]; }

template <typename T>
constexpr const T& Array<T>::operator[](const size_t index)
const noexcept { return m_array[index]; }

template <typename T>
constexpr void Array<T>::Destroy()
noexcept {
    if (m_array != nullptr)
        rune::destroy(m_array, m_size);
}

template <typename T>
constexpr void Array<T>::Free()
noexcept {
    if (m_array != nullptr)
        rune::free(m_array, m_capacity);
}
