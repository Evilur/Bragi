#pragma once

#include "rune/forward.h"
#include "rune/move.h"
#include "util/class_traits.h"

#include <cstddef>

/**
 * A simple ring queue implementation
 * @author Evilur <the.evilur@gmail.com>
 */
template <typename T, size_t N>
class Queue final {
public:
    static_assert(N > 0, "The queue can not be zero-length");

    PREVENT_COPY_ALLOW_MOVE(Queue);

    Queue() noexcept = default;

    ~Queue() noexcept = default;

    template <typename U>
    constexpr void Push(U&& value) noexcept;

    [[nodiscard]]
    constexpr T Pop() noexcept;

    constexpr void Clear() noexcept;

    [[nodiscard]]
    constexpr size_t Size() const noexcept;

    [[nodiscard]]
    constexpr bool IsEmpty() const noexcept;

    [[nodiscard]]
    constexpr bool IsFull() const noexcept;

private:
    T m_data[N] { };
    size_t m_head = 0;
    size_t m_tail = 0;
    size_t m_size = 0;
};

template <typename T, size_t N>
template <typename U>
constexpr void Queue<T, N>::Push(U&& value) noexcept {
    assert(!IsFull() && "There is no free space in the queue to push");

    /* Set the new value */
    m_data[m_tail] = rune::forward(value);

    /* Increase the size */
    ++m_size;

    /* Update the tail */
    ++m_tail;
    if (m_tail == N) m_tail = 0;
}

template <typename T, size_t N>
constexpr T Queue<T, N>::Pop() noexcept {
    assert(!IsEmpty() && "The queue has no elements to pop");

    /* Get the value from the buffer */
    T value = rune::move(m_data[m_head]);

    /* Decrease the size */
    --m_size;

    /* Update the head */
    ++m_head;
    if (m_head == N) m_head = 0;

    /* Return the value */
    return value;
}

template <typename T, size_t N>
constexpr void Queue<T, N>::Clear() noexcept {
    /* Reset the size */
    m_size = 0;

    /* Reset the head and the tail */
    m_head = 0;
    m_tail = 0;
}

template <typename T, size_t N>
constexpr size_t Queue<T, N>::Size() const noexcept { return m_size; }

template <typename T, size_t N>
constexpr bool Queue<T, N>::IsEmpty() const
noexcept { return m_size == 0; }

template <typename T, size_t N>
constexpr bool Queue<T, N>::IsFull() const
noexcept { return m_size == N; }
