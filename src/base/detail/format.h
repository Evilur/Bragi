#pragma once

#include "base/memory.h"
#include "trait/class_traits.h"
#include "type/dynamic_array.h"
#include "type/nullable.h"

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
    consteval StaticFormatter(const char (&format)[N]) noexcept;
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
consteval StaticFormatter<N>::StaticFormatter(const char (&format)[N])
noexcept {
    /* Get the string size */
    const size_t size = N - 1;

    /* Create dynamic arrays to store strings and substitutions */
    DynamicArray<string_t> strings_array(4);
    DynamicArray<substitution_t> substitutions_array(4);
    DynamicArray<ChunkType> chunk_types(8);

    /* Get the strings and substitutions */
    for (size_t i = 0; i < size; ++i) {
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
    for (size_t i = 0; i < chunksNum; ++i) {
        const size_t len = strings[i].Get(buffer, 1024);
        buffer[len] = '\0';
        printf("\033[3%um  - %s",
               chunks[i] == ChunkType::STRING ? 1 : 2,
               chunks[i] == ChunkType::STRING ? "String:" : "Sub:");
        printf("%s\n", buffer);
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
    (void)buffer;
    return 0;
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
