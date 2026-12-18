#pragma once

#include "base/memory.h"
#include "base/string.h"
#include "exception/static_formatter_exception.h"
#include "trait/class_traits.h"
#include "trait/concept_traits.h"
#include "type/dynamic_array.h"

#include <cstddef>
#include <cstdint>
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
    size_t substitutionsNum;
    const ChunkType* chunkTypes;
    const string_t* strings;
    const substitution_t* substitutions;

    PREVENT_COPY_AND_MOVE(StaticFormatter);
    consteval StaticFormatter(const char (&format)[N]);
    constexpr ~StaticFormatter() noexcept = default;

    template <typename... Args>
    size_t Print(
        char* buffer, size_t size, const Args... args
    ) const noexcept;

private:
    enum class ArgType : uint8_t {
        INT8,   U_INT8,
        INT16,  U_INT16,
        INT32,  U_INT32,
        INT64,  U_INT64,
        BOOL,   CHAR,
        FLOAT,  DOUBLE,
        STRING, POINTER,
    };

    class Argument {
    public:
        const void* const ptr;
        const ArgType type;

        ALLOW_COPY_ALLOW_MOVE(Argument);

        template <typename T>
        Argument(const T& arg) noexcept;

        ~Argument() noexcept = default;

    private:
        template <typename T>
        static ArgType GetType();
    };

    struct substitution_t {
        ALLOW_COPY_ALLOW_MOVE(substitution_t);
        consteval substitution_t(const char* buffer, size_t size) noexcept;
        constexpr ~substitution_t() noexcept = default;

        [[nodiscard]]
        size_t Get(
            char* buffer, size_t size, const Argument& arg
        ) const noexcept;

        template <typename T>
        requires (std::is_integral_v<T>)
        [[nodiscard]]
        size_t ParseInteger(
            char* buffer, size_t size, T integer
        ) const noexcept;

        template <typename T>
        requires (std::is_floating_point_v<T>)
        [[nodiscard]]
        size_t ParseFloating(
            char* buffer, size_t size, T floating
        ) const noexcept;

        [[nodiscard]]
        size_t ParseBoolean(
            char* buffer, size_t size, bool boolean
        ) const noexcept;

        template <typename T>
        requires (is_char_type<T>)
        [[nodiscard]]
        size_t ParseChar(
            char* buffer, size_t size, T chr
        ) const noexcept;

        [[nodiscard]]
        size_t ParseString(
            char* buffer, size_t size, const char* string
        ) const noexcept;
    };

    struct string_t {
        const char* string;
        size_t stringSize;

        ALLOW_COPY_ALLOW_MOVE(string_t);
        consteval string_t(const char* buffer, size_t size) noexcept;
        constexpr ~string_t() noexcept = default;

        [[nodiscard]]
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
                throw StaticFormatterException(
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
            strings_array.Push(string_t(begin, size_t(brace - begin)));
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
                    throw StaticFormatterException(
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
            throw StaticFormatterException(
                "Error while parsing the formatted string: "
                "Unclosed '{' character"
            );

        /* Check just in case */
        if (*ptr != '}')
            throw StaticFormatterException(
                "Unknown error while parsing the formatted string"
            );

        /* Save the substitution */
        substitutions_array.Push(
            substitution_t(brace + 1, size_t(ptr - (brace + 1)))
        );
        chunk_types.Push(ChunkType::SUBSTITUTION);

        /* Update the pointers */
        begin = ptr + 1;
        brace = ptr;
    }

    /* Add the trailing string */
    if (begin < end) {
        strings_array.Push(string_t(begin, size_t(end - begin)));
        chunk_types.Push(ChunkType::STRING);
    }

    /* Save the strings and the substitutions to the static memory */
    strings = std::define_static_array(std::span<string_t>(
         strings_array.Data(), strings_array.Size()
    )).data();
    substitutionsNum = substitutions_array.Size();
    substitutions = std::define_static_array(std::span<substitution_t>(
        substitutions_array.Data(), substitutionsNum
    )).data();

    /* Save the chunk types to the static memory */
    chunksNum = chunk_types.Size();
    chunkTypes = std::define_static_array(std::span<ChunkType>(
        chunk_types.Data(), chunksNum
    )).data();
}

template <size_t N>
template <typename... Args>
inline size_t StaticFormatter<N>::Print(
    char* const buffer, const size_t size, const Args... args
) const noexcept {
    if (substitutionsNum != sizeof...(Args))
        throw StaticFormatterException("Invalid arguments number");

    /* Create an array of arguments */
    const Argument arguments[sizeof...(args)] = { Argument(args)... };

    /* The result size */
    size_t result_size = 0;

    /* Loop throw all the chunks */
    for (size_t i = 0, str_i = 0, sub_i = 0; i < chunksNum; ++i) {
        /* Get the chunk type */
        ChunkType chunk_type = chunkTypes[i];

        /* Get the buffer pointer and the available_size size */
        const size_t available_size =
            size > result_size ?
            size - result_size :
            0;
        char* const buffer_ptr =
            available_size > 0 ? buffer + result_size : nullptr;

        /* Handle the string chunk */
        if (chunk_type == ChunkType::STRING) {
            result_size += strings[str_i].Get(
                buffer_ptr, available_size
            );
            ++str_i;
        }

        /* Handle the substitution chunk */
        else {
            result_size += substitutions[sub_i].Get(
                buffer_ptr, available_size,
                arguments[sub_i]
            );
            ++sub_i;
        }
    }

    /* Add the trailing null-terminator */
    if (size > result_size) buffer[result_size] = '\0';

    /* Return the result size */
    return result_size;
}

template <size_t N>
template <typename T>
inline StaticFormatter<N>::Argument::Argument(const T& arg)
noexcept : ptr(&arg), type(GetType<T>()) { }

template <size_t N>
template <typename T>
inline StaticFormatter<N>::ArgType
StaticFormatter<N>::Argument::GetType() {
    if constexpr (std::is_integral_v<T>) {
        if constexpr (is_char_type<T>) {
            return ArgType::CHAR;
        } else if constexpr (std::is_same_v<T, bool>) {
            return ArgType::BOOL;
        } else if constexpr (sizeof(T) == 1) {
            if constexpr (std::is_signed_v<T>) return ArgType::INT8;
            else return ArgType::U_INT8;
        } else if constexpr (sizeof(T) == 2) {
            if constexpr (std::is_signed_v<T>) return ArgType::INT16;
            else return ArgType::U_INT16;
        } else if constexpr (sizeof(T) == 4) {
            if constexpr (std::is_signed_v<T>) return ArgType::INT32;
            else return ArgType::U_INT32;
        } else if constexpr (sizeof(T) == 8) {
            if constexpr (std::is_signed_v<T>) return ArgType::INT64;
            else return ArgType::U_INT64;
        }
    } else if constexpr (std::is_floating_point_v<T>) {
        if constexpr (std::is_same_v<T, float>)
            return ArgType::FLOAT;
        else if constexpr (std::is_same_v<T, double>)
            return ArgType::DOUBLE;
    } else if constexpr (std::is_pointer_v<T> || std::is_null_pointer_v<T>) {
        if constexpr (is_char_type<std::remove_pointer_t<T>>)
            return ArgType::STRING;
        else
            return ArgType::POINTER;
    }

    /* This code should never be exceuted */
    throw StaticFormatterException("Invalid argument");
}

template <size_t N>
consteval StaticFormatter<N>::substitution_t::substitution_t(
    const char* const buffer, const size_t size
) noexcept {
    (void)buffer;
    (void)size;
}

template <size_t N>
inline size_t StaticFormatter<N>::substitution_t::Get(
    char* const buffer, const size_t size, const Argument& arg
) const noexcept {
    switch (arg.type) {
        case ArgType::INT8:
            return ParseInteger(buffer, size, *(const int8_t*)arg.ptr);
        case ArgType::U_INT8:
            return ParseInteger(buffer, size, *(const uint8_t*)arg.ptr);
        case ArgType::INT16:
            return ParseInteger(buffer, size, *(const int16_t*)arg.ptr);
        case ArgType::U_INT16:
            return ParseInteger(buffer, size, *(const uint16_t*)arg.ptr);
        case ArgType::INT32:
            return ParseInteger(buffer, size, *(const int32_t*)arg.ptr);
        case ArgType::U_INT32:
            return ParseInteger(buffer, size, *(const uint32_t*)arg.ptr);
        case ArgType::INT64:
            return ParseInteger(buffer, size, *(const int64_t*)arg.ptr);
        case ArgType::U_INT64:
            return ParseInteger(buffer, size, *(const uint64_t*)arg.ptr);
        case ArgType::BOOL:
            return ParseBoolean(buffer, size, *(const bool*)arg.ptr);
        case ArgType::CHAR:
            return ParseChar(buffer, size, *(const char*)arg.ptr);
        case ArgType::FLOAT:
            return ParseFloating(buffer, size, *(const float*)arg.ptr);
        case ArgType::DOUBLE:
            return ParseFloating(buffer, size, *(const double*)arg.ptr);
        case ArgType::STRING:
            return ParseString(buffer, size, *(const char* const*)arg.ptr);
        case ArgType::POINTER: return 0;
    }

    /* This code should never be exceuted */
    return 0;
}

template <size_t N>
template <typename T>
requires (std::is_integral_v<T>)
[[nodiscard]]
inline size_t StaticFormatter<N>::substitution_t::ParseInteger(
    char* buffer, size_t size, T integer
) const noexcept {
    /* Get the unsigned type */
    using unsigned_t = std::make_unsigned_t<T>;

    /* Set this for negative signed types */
    [[maybe_unused]] bool negative;
    if (std::is_signed_v<T>)
        negative = integer < 0;

    /* Get the absolute value */
    unsigned_t abs_value = (unsigned_t)integer;
    if constexpr (std::is_signed_v<T>)
        if (negative)
            abs_value = unsigned_t(0) - abs_value;

    /* Create the buffer to store the result */
    char digits[std::numeric_limits<unsigned_t>::digits10 + 1];
    char* digits_ptr = digits + sizeof(digits) - 1;

    /* Save the result size here */
    size_t result_size = 0;

    /* Get the digits one by one from the end to the start */
    do
    {
        /* Get the last digit and remove it form the integer */
        unsigned_t digit = abs_value % unsigned_t(10);
        abs_value /= unsigned_t(10);

        /* Write the char from the end of the buffer */
        *digits_ptr = (char)('0' + digit);

        /* Increase the result size and update the pointer */
        ++result_size;
        --digits_ptr;
    } while (abs_value != 0);

    /* For the negative signed integers */
    if constexpr (std::is_signed_v<T>) {
        if (negative) {
            /* Write the minus in the end */
            *digits_ptr = '-';

            /* Update the result size and the pointer */
            ++result_size;
            --digits_ptr;
        }
    }

    /* Calc the copy size */
    const size_t copy_size = base::min(size, result_size);

    /* Copy the value to the buffer */
    if (buffer != nullptr) base::memcpy(buffer, digits_ptr + 1, copy_size);

    /* Return the result size
     * (even if we didn't write the full to the buffer) */
    return result_size;
}

template <size_t N>
template <typename T>
requires (std::is_floating_point_v<T>)
[[nodiscard]]
inline size_t StaticFormatter<N>::substitution_t::ParseFloating(
    char* const buffer, const size_t size, const T floating
) const noexcept {
    (void)buffer;
    (void)size;
    (void)floating;
    throw StaticFormatterException("Not implemented yet");
}

template <size_t N>
[[nodiscard]]
size_t StaticFormatter<N>::substitution_t::ParseBoolean(
    char* const buffer, const size_t size, const bool boolean
) const noexcept {
    /* String boolean presentations */
    static constexpr const char TRUE_VALUE[] = "true";
    static constexpr const char FALSE_VALUE[] = "false";

    /* Get the string and its size */
    const char* string;
    size_t length;
    if (boolean) { string = TRUE_VALUE; length = sizeof(TRUE_VALUE) - 1; }
    else { string = FALSE_VALUE; length = sizeof(FALSE_VALUE) - 1; }

    /* Calc the copy size */
    const size_t copy_size = base::min(size, length);

    /* Copy the value to the buffer */
    if (buffer != nullptr) base::memcpy(buffer, string, copy_size);

    /* Return the result size
     * (even if we didn't write the full string to the buffer) */
    return length;
}

template <size_t N>
template <typename T>
requires (is_char_type<T>)
[[nodiscard]]
size_t StaticFormatter<N>::substitution_t::ParseChar(
    char* const buffer, const size_t size, T chr
) const noexcept {
    if (size > 0 && buffer != nullptr) *buffer = chr;
    return 1;
}

template <size_t N>
inline size_t StaticFormatter<N>::substitution_t::ParseString(
    char* const buffer, const size_t size, const char* const string
) const noexcept {
    /* Get the string length */
    const size_t length = base::strlen(string);

    /* Calc the copy size */
    const size_t copy_size = base::min(size, length);

    /* Copy the string */
    if (buffer != nullptr) base::memcpy(buffer, string, copy_size);

    /* Return the string length (even if we didn't copy it all) */
    return length;
}

template <size_t N>
consteval StaticFormatter<N>::string_t::string_t(
    const char* buffer, size_t size
) noexcept {
    /* Temporary save the string here */
    Array<char> result_string(size);

    /* Save the string */
    for (const char* const end = buffer + size;;) {
        /* Try to find the escaped braces */
        const char* const brace =
            base::strnpbrk(buffer, size_t(end - buffer), "{}");

        /* If there is no brace in the string */
        if (brace == nullptr) {
            /* Save the string and exit */
            result_string.Push(buffer, size_t(end - buffer));
            break;
        }

        /* We don't need to check for the next brace.
         * Save the string until the brace char */
        result_string.Push(buffer, size_t(brace - buffer) + 1);

        /* Skip the next brace char */
        buffer = brace + 2;
    }

    /* Create a static array from the result string */
    stringSize = result_string.Size();
    string = std::define_static_array(std::span<const char>(
        result_string.Data(), stringSize
    )).data();
}

template <size_t N>
inline size_t StaticFormatter<N>::string_t::Get(
    char* const buffer, const size_t size
) const noexcept {
    const size_t copy_size = base::min(size, stringSize);
    if (buffer != nullptr) base::memcpy(buffer, string, copy_size);
    return copy_size;
}

} // namespace base::detail
