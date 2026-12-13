#pragma once

#include "base/memory.h"
#include "type/dynamic_array.h"
#include "type/nullable.h"
#include "trait/class_traits.h"

#include <cstddef>
#include <cstdio>
#include <meta>
#include <span>

namespace base::detail {

template <size_t N>
class StaticFormatter final {
struct chunk_t;
public:
    const chunk_t* chunks = nullptr;
    size_t chunksNum = 0;

    PREVENT_COPY_AND_MOVE(StaticFormatter);
    consteval StaticFormatter(const char (&format)[N]) noexcept;
    constexpr ~StaticFormatter() noexcept = default;

    template <typename... Args>
    void Print(Args... args) const noexcept;

private:
    struct chunk_t {
        ALLOW_COPY_ALLOW_MOVE(chunk_t);
        consteval chunk_t() noexcept = default;
        virtual constexpr ~chunk_t() noexcept = default;

        virtual size_t Get(
            char* buffer, size_t size
        ) const noexcept;
    };

    struct substitution_t final : public chunk_t {
        const char* const string;
        const size_t stringSize;

        ALLOW_COPY_ALLOW_MOVE(substitution_t);
        consteval substitution_t(const char* ptr, size_t size) noexcept;
        constexpr ~substitution_t() noexcept final = default;

        size_t Get(
            char* buffer, size_t size
        ) const noexcept final;
    };

    struct string_t final : public chunk_t {
        const char* const string;
        const size_t stringSize;

        ALLOW_COPY_ALLOW_MOVE(string_t);
        consteval string_t(const char* ptr, size_t size) noexcept;
        constexpr ~string_t() noexcept final = default;

        size_t Get(
            char* buffer, size_t size
        ) const noexcept final;
    };
};

/********************/
/** Initializations */
/********************/

template <size_t N>
consteval StaticFormatter<N>::StaticFormatter(const char (&format)[N])
noexcept {

    /* Get the string size */
    const size_t size = N - 1;

    /* Create dynamic arrays to store strings and substitutions */
    DynamicArray<const chunk_t*> format_chunks(32);

    /* Get the strings and substitutions */
    for (size_t i = 0; i < size; ++i) {
        /* If we found the curly brace */
        if (format[i] == '{') {
            /* Go to the next char */
            ++i;

            /* Check for the next char */
            if (i >= size || format[i] == '{') continue;

            /* Save the start of the substitution */
            const char* const start_ptr = format + i;
            const size_t start_index = i;

            /* Go to the end of this substitution */
            for (size_t nesting = 1; i < size && nesting > 0; ++i) {
                if (format[i] == '{') ++nesting;
                else if (format[i] == '}') --nesting;
            }

            /* Save the substitution */
            format_chunks.Push(std::define_static_object(
                substitution_t(start_ptr, i - start_index)
            ));
        } else {
            /* Save the start of the string */
            const char* const start_ptr = format + i;
            const size_t start_index = i;

            /* Go the end of the string */
            while (i < size && format[i] != '{') i++;

            /* Save the string */
            format_chunks.Push(nullptr);
        }
    }

    /* Save the chunks to the static memory */
    chunksNum = format_chunks.Size();
}

template <size_t N>
template <typename... Args>
inline void StaticFormatter<N>::Print(Args... args) const noexcept {
    (void)(args || ...);

    char buffer[1024];
    for (size_t i = 0; i < chunksNum; ++i) {
        //const chunk_t* chunk = chunks[i];
        //const size_t len = chunk->Get(buffer, 1024);
        buffer[0] = '\0';
        printf("%s\n-------\n", buffer);
    }
}

template <size_t N>
consteval StaticFormatter<N>::substitution_t::substitution_t(
    const char* const ptr, const size_t size
) noexcept : string(
        std::define_static_array(std::span<const char>(ptr, size)).data()
), stringSize(size) {
}

template <size_t N>
inline size_t StaticFormatter<N>::substitution_t::Get(
    char* buffer, const size_t size
) const noexcept {
    return size;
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
