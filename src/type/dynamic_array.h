#pragma once

#include "util/move.h"

#include <cstdint>
#include <memory>

/**
 * A simple implementation of a dynamic array with variable length
 * @author Evilur <the.evilur@gmail.com>
 */
template <typename T>
class DynamicArray final {
public:
    DynamicArray();
    explicit DynamicArray(uint32_t capacity);

    DynamicArray(const DynamicArray & other);
    DynamicArray &operator=(const DynamicArray & other);
    DynamicArray(DynamicArray && other) noexcept;
    DynamicArray &operator=(DynamicArray && other) noexcept;

    [[nodiscard]]
    operator T*() noexcept;

    ~DynamicArray() noexcept;

    [[nodiscard]]
    T* Data() noexcept;

    [[nodiscard]]
    uint32_t Size() const noexcept;

    [[nodiscard]]
    bool IsEmpty() const noexcept;

    void Push(const T& element);
    void Push(T&& element);

    [[nodiscard]]
    T& operator[](uint32_t index) noexcept;
    [[nodiscard]]
    const T& operator[](uint32_t index) const noexcept;

private:
    uint32_t _capacity;
    uint32_t _size = 0;
    T* _array;

    void Release() noexcept;

    void Grow();
};

template <typename T>
inline DynamicArray<T>::DynamicArray()
    : DynamicArray(8) { }

template <typename T>
inline DynamicArray<T>::DynamicArray(const uint32_t capacity)
    : _capacity(capacity),
    _array((T*)::operator new(sizeof(T) * capacity)) { }

template <typename T>
inline DynamicArray<T>::DynamicArray(const DynamicArray& other)
    : DynamicArray(other._capacity) {
    /* Copy copy elements to the array */
    std::uninitialized_copy(other._array, other._array + other._size, _array);
    _size = other._size;
}

template <typename T>
inline DynamicArray<T>&
DynamicArray<T>::operator=(const DynamicArray& other) {
    /* Check for the self-assignment */
    if (this == &other) return *this;

    /* Call the copy constructor and return the result */
    return *this = DynamicArray(other);
}

template <typename T>
inline DynamicArray<T>::DynamicArray(DynamicArray&& other) noexcept
    : _capacity(other._capacity),
    _size(other._size),
    _array(other._array) {
    /* Null the other'uint32_t values */
    other._capacity = 0;
    other._size = 0;
    other._array = nullptr;
}

template <typename T>
inline DynamicArray<T>&
DynamicArray<T>::operator=(DynamicArray&& other) noexcept {
    /* Check for the self-assignment */
    if (this == &other) return *this;

    /* Free the original memory */
    Release();

    /* Move the values from the other object */
    _capacity = other._capacity;
    _size = other._size;
    _array = other._array;

    /* Null the other'uint32_t values */
    other._capacity = 0;
    other._size = 0;
    other._array = nullptr;

    /* Return *this */
    return *this;
}

template <typename T>
inline DynamicArray<T>::~DynamicArray()
noexcept { Release(); }

template <typename T>
inline T* DynamicArray<T>::Data() noexcept { return _array; }

template <typename T>
inline uint32_t DynamicArray<T>::Size() const
noexcept { return _size; }

template <typename T>
inline bool DynamicArray<T>::IsEmpty() const
noexcept { return _size < 1; }

template <typename T>
inline void DynamicArray<T>::Push(const T& element) {
    /* Check for a free space */
    if (_size == _capacity) Grow();

    /* Push the element to the array and increase the size */
    ::new (_array + _size) T(element);
    ++_size;
}

template <typename T>
inline void DynamicArray<T>::Push(T&& element) {
    /* Check for a free space */
    if (_size == _capacity) Grow();

    /* Push the element to the array and increase the size */
    ::new (_array + _size) T(move(element));
    ++_size;
}

template <typename T>
inline T& DynamicArray<T>::operator[](const uint32_t index)
noexcept { return _array[index]; }

template <typename T>
inline const T& DynamicArray<T>::operator[](const uint32_t index)
const noexcept { return _array[index]; }

template <typename T>
inline DynamicArray<T>::operator T*() noexcept { return _array; }

template <typename T>
inline void DynamicArray<T>::Release() noexcept {
    std::destroy(_array, _array + _size);
    ::operator delete(_array);
}

template <typename T>
inline void DynamicArray<T>::Grow() {
    /* Calculate the new capacity */
    const uint32_t new_capacity = _capacity < 1 ? 8 : _capacity * 2;

    /* Create a new array with the new capacity, and update the capacity */
    T* new_array = (T*)::operator new(sizeof(T) * new_capacity);
    _capacity = new_capacity;

    /* Copy the old array to the new one */
    std::uninitialized_move(_array, _array + _size, new_array);

    /* Free the memory and replace the old array with the new one */
    Release();
    _array = new_array;
}
