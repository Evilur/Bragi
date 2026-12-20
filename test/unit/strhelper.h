#pragma once

#include <cstddef>
#include <cstdint>
#include <cstdlib>

namespace strhelper {

inline void generate_string (char* buffer, size_t size) noexcept;

inline void generate_string (char* buffer, const size_t size) noexcept {
    static constexpr const char* const CHUNKS[] = {
        "abc", "ABC", "xyz", "XYZ", "Hello, World!",
        "1", "2", "3", "4", "5", "6", "7", "8", "9", "0",
        "A", "B", "C", "D", "E", "F", "G", "H", "I", "J", "K", "L", "M",
        "N", "O", "P", "Q", "R", "S", "T", "U", "V", "W", "X", "Y", "Z",
        "a", "b", "c", "d", "e", "f", "g", "h", "i", "j", "k", "l", "m",
        "n", "o", "p", "q", "r", "s", "t", "u", "v", "w", "x", "y", "z",
    };

    /* Reset the generator */
    srand((uint32_t)size);

    /* Get the buffer end */
    const char* const buffer_end = buffer + size - 1;
    while (buffer < buffer_end) {
        const char* chunk_ptr =
            CHUNKS[(size_t)rand() %
            (sizeof(CHUNKS) / sizeof(CHUNKS[0]))];
        while (*chunk_ptr != '\0' && buffer < buffer_end) {
            *buffer = *chunk_ptr;
            ++chunk_ptr;
            ++buffer;
        }
    }

    /* Set the null-terminator */
    *buffer = '\0';
};

}  // namespace strhelper
