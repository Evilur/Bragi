#pragma once

#include "base/memory.h"
#include "base/string.h"
#include "exception/static_format_exception.h"
#include "trait/class_traits.h"
#include "type/dynamic_array.h"

#include <cstddef>
#include <cstdio>
#include <meta>
#include <span>

namespace base::detail {

template <size_t N>
class StaticFormatter final {
    enum class ChunkType : uint8_t { SUBSTITUTION, STRING };
    struct string_t;
    struct substitution_t;

public:
    size_t chunksNum;
    const ChunkType* chunks;
    const string_t* strings;
    const substitution_t* substitutions;

    PREVENT_COPY_AND_MOVE(StaticFormatter);
    consteval StaticFormatter(const char (&format)[N]);
    constexpr ~StaticFormatter() noexcept = default;

    template <typename... Args>
    void Print(Args... args) const noexcept;

private:
    struct substitution_t {
        const char* string;
        size_t stringSize;

        ALLOW_COPY_ALLOW_MOVE(substitution_t);
        consteval substitution_t(const char* ptr, size_t size) noexcept;
        constexpr ~substitution_t() noexcept = default;

        size_t Get(
            char* buffer, size_t size
        ) const noexcept;
    };

    struct string_t {
        const char* string;
        size_t stringSize;

        ALLOW_COPY_ALLOW_MOVE(string_t);
        consteval string_t(const char* ptr, size_t size) noexcept;
        constexpr ~string_t() noexcept = default;

        size_t Get(
            char* buffer, size_t size
        ) const noexcept;
    };
};

/********************/
/** Initializations */
/********************/

template <size_t N>
consteval StaticFormatter<N>::StaticFormatter(const char (&format)[N]) {
    /* Create dynamic arrays to store strings and substitutions */
    DynamicArray<string_t> strings_array(4);
    DynamicArray<substitution_t> substitutions_array(4);
    DynamicArray<ChunkType> chunk_types(8);

    /* Save the begin and the end of the format string */
    const char* begin = format;
    const char* const end = format + N - 1;

    /* Get the strings and substitutions */
    for (const char* brace = base::strnpbrk(begin, size_t(end - begin), "{}");
         brace != nullptr && brace < end;
         ++brace, brace = base::strnpbrk(brace, size_t(end - brace), "{}")) {
        /* If the brace point to the close brace */
        if (brace[0] == '}') {
            /* Check for the unpared close brace */
            if (brace + 1 >= end || brace[1] != '}')
                throw StaticFormatException(
                    "Error while parsing the formatted string: "
                    "Unpaired '}' character"
                );

            /* If this is just an escaped brace */
            ++brace;
            continue;
        }

        /* Check for the escaped open brace */
        if (brace + 1 < end && brace[1] == '{') {
            ++brace;
            continue;
        }

        /* If all is OK, try to save the string */
        if (brace > begin) {
            strings_array.Push(string_t(begin, brace - begin));
            chunk_types.Push(ChunkType::STRING);
        }

        /* Get the substitution close brace */
        const char* ptr = brace + 1;
        for (size_t depth = 1; ptr < end; ++ptr) {
            /* Check for the braces */
            if (*ptr == '{') {
                /* Increase the depth */
                ++depth;

                /* Check for the invalid depth */
                if (depth > 2)
                    throw StaticFormatException(
                        "Error while parsing the formatted string: "
                        "Invalid substitution"
                    );
            } else if (*ptr == '}') {
                /* Decrease the depth */
                --depth;

                /* Check for the zero depth */
                if (depth == 0) break;
            }
        }

        /* Check for the unclosed brace */
        if (ptr >= end)
            throw StaticFormatException(
                "Error while parsing the formatted string: "
                "Unclosed '{' character"
            );

        /* Check just in case */
        if (*ptr != '}')
            throw StaticFormatException(
                "Unknown error while parsing the formatted string"
            );

        /* Save the substitution */
        substitutions_array.Push(
            substitution_t(brace + 1, ptr - (brace + 1))
        );
        chunk_types.Push(ChunkType::SUBSTITUTION);

        /* Update the pointers */
        begin = ptr + 1;
        brace = ptr;
    }

    /* Add the trailing string */
    if (begin < end) {
        strings_array.Push(string_t(begin, end - begin));
        chunk_types.Push(ChunkType::STRING);
    }

    /* Save the strings and the substitutions to the static memory */
    strings = std::define_static_array(std::span<string_t>(
         strings_array.Data(), strings_array.Size()
    )).data();
    substitutions = std::define_static_array(std::span<substitution_t>(
        substitutions_array.Data(), substitutions_array.Size()
    )).data();

    /* Save the chunk types to the static memory */
    chunksNum = chunk_types.Size();
    chunks = std::define_static_array(std::span<ChunkType>(
        chunk_types.Data(), chunksNum
    )).data();
}

template <size_t N>
template <typename... Args>
inline void StaticFormatter<N>::Print(Args... args) const noexcept {
    (void)(args || ...);

    char buffer[1024];
    for (size_t i = 0, str_i = 0, sub_i = 0; i < chunksNum; ++i) {
        if (chunks[i] == ChunkType::STRING) {
            const size_t len = strings[str_i].Get(buffer, sizeof(buffer) - 1);
            buffer[len] = '\0';
            ++str_i;
        } else {
            buffer[0] = '{';
            const size_t len = substitutions[sub_i].Get(buffer + 1, sizeof(buffer) - 3);
            buffer[len + 1] = '}';
            buffer[len + 2] = '\0';
            ++sub_i;
        }

        printf("\033[3%um  - %s %s\n",
               chunks[i] == ChunkType::STRING ? 1u : 2u,
               chunks[i] == ChunkType::STRING ? "String:" : "Sub:",
               buffer);
    }
}

template <size_t N>
consteval StaticFormatter<N>::substitution_t::substitution_t(
    const char* const ptr, const size_t size
) noexcept : string(
    std::define_static_array(std::span<const char>(ptr, size)).data()
), stringSize(size) { }

template <size_t N>
inline size_t StaticFormatter<N>::substitution_t::Get(
    char* buffer, const size_t size
) const noexcept {
    if (stringSize == 0) return 0;
    const size_t copy_size = base::min(size, stringSize);
    base::memcpy(buffer, string, copy_size);
    return copy_size;
}

template <size_t N>
consteval StaticFormatter<N>::string_t::string_t(
    const char* const ptr, const size_t size
) noexcept : string(
    std::define_static_array(std::span<const char>(ptr, size)).data()
), stringSize(size) { }

template <size_t N>
inline size_t StaticFormatter<N>::string_t::Get(
    char* const buffer, const size_t size
) const noexcept {
    const size_t copy_size = base::min(size, stringSize);
    base::memcpy(buffer, string, copy_size);
    return copy_size;
}

} // namespace base::detail
