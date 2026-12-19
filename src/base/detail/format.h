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
    ) const;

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
        class Spec {
        public:
            /* First two bytes show us a type of the spec
             * Others store the value */
            uint32_t width = uint32_t(DynArgType::NONE);
            uint32_t precision = uint32_t(DynArgType::NONE);

            /* Default storages */
            char fill = ' ';
            char type = '\0';

            /* Flags: align, sign, prefix, zero */
            uint8_t flags = 0;

            enum class DynArgType : uint8_t {
                NONE     = 0x0,
                LITERAL  = 0x1,
                ARGUMENT = 0x2,
            };

            enum class Align : uint8_t {
                DEFAULT = 0x0,
                LEFT    = 0x1,
                RIGHT   = 0x2,
                CENTER  = 0x3,
            };

            enum class Sign : uint8_t {
                POSITIVE = 0x1,
                NEGATIVE = 0x0,
                SPACE    = 0x2,
            };

            static constexpr uint8_t ALIGN_SHIFT  = 0x0;
            static constexpr uint8_t SIGN_SHIFT   = 0x2;
            static constexpr uint8_t PREFIX_SHIFT = 0x4;
            static constexpr uint8_t ZERO_SHIFT   = 0x5;

            static constexpr uint8_t ALIGN_MASK   = 0b11u << ALIGN_SHIFT;
            static constexpr uint8_t SIGN_MASK    = 0b11u << SIGN_SHIFT;
            static constexpr uint8_t PREFIX_MASK  = 0b1u  << PREFIX_SHIFT;
            static constexpr uint8_t ZERO_MASK    = 0b1u  << ZERO_SHIFT;

            ALLOW_COPY_ALLOW_MOVE(Spec);
            consteval Spec(const char* string_ptr, size_t size) noexcept;
            constexpr ~Spec() noexcept = default;

            [[nodiscard]]
            DynArgType GetWidthType() const noexcept;

            [[nodiscard]]
            uint32_t GetWidth() const noexcept;

            [[nodiscard]]
            DynArgType GetPrecisionType() const noexcept;

            [[nodiscard]]
            uint32_t GetPrecision() const noexcept;

            [[nodiscard]]
            Align GetAlign() const noexcept;

            [[nodiscard]]
            Sign GetSign() const noexcept;

            [[nodiscard]]
            bool GetPrefix() const noexcept;

            [[nodiscard]]
            bool GetZero() const noexcept;

        private:
            static consteval uint32_t SetDynArg(
                DynArgType arg_type, uint32_t value
            ) noexcept;

            static DynArgType GetDynArgType(uint32_t spec) noexcept;

            static uint32_t GetDynArgValue(uint32_t spec) noexcept;
        } m_spec;

        ALLOW_COPY_ALLOW_MOVE(substitution_t);
        consteval substitution_t(const char* string_ptr, size_t size) noexcept;
        constexpr ~substitution_t() noexcept = default;

        [[nodiscard]]
        size_t Get(
            char* buffer, size_t size, const Argument* args, size_t index
        ) const noexcept;

    private:
        static constexpr const char* const ALPHABET_LOWERCASE =
            "0123456789abcdef";
        static constexpr const char* const ALPHABET_UPPERCASE =
            "0123456789ABCDEF";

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

        [[nodiscard]]
        size_t ParsePointer(
            char* buffer, size_t size, uintptr_t value
        ) const noexcept;
    };

    struct string_t {
        const char* string;
        size_t stringSize;

        ALLOW_COPY_ALLOW_MOVE(string_t);
        consteval string_t(const char* string_ptr, size_t size) noexcept;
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
) const {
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
                arguments, sub_i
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

    /* This code should never be executed */
    throw StaticFormatterException("Invalid argument");
}

template <size_t N>
consteval StaticFormatter<N>::substitution_t::substitution_t(
    const char* const string_ptr, const size_t size
) noexcept : m_spec(string_ptr, size) { }

template <size_t N>
inline size_t StaticFormatter<N>::substitution_t::Get(
    char* const buffer, const size_t size,
    const Argument* const args, const size_t index
) const noexcept {
    /* Get the current argument */
    const Argument& arg = args[index];

    /* Handle the argument */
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
        case ArgType::POINTER:
            return ParsePointer(
                buffer, size, uintptr_t(*(const void* const*)arg.ptr)
            );
    }

    /* This code should never be executed */
    FATAL_LOG("Invalid argument type");
    abort();
}

template <size_t N>
consteval StaticFormatter<N>::substitution_t::Spec::Spec(
    const char* string_ptr, const size_t size
) noexcept {
    /* Check for the empty parameters */
    if (size == 0) return;

    /* Get the string end */
    const char* const string_end = string_ptr + size;

    /* Skip the argument index */
    /* TODO: Handle this correctly */
    string_ptr = base::strnchr<const char>(
        string_ptr, size_t(string_end - string_ptr), ':'
    );
    if (string_ptr == nullptr) return;
    ++string_ptr;

    /* Check for the string end */
    if (string_ptr >= string_end) return;

    /* Function to set the flag with the right shift */
    const auto set_flag = [&flags = this->flags](uint8_t value, uint8_t shift)
    noexcept -> void {
        flags |= uint8_t(value << shift);
    };

    /* Check for the fill + align */
    {
        /* Check for the align char: <^> */
        const auto is_align_char = [](const char chr)
        noexcept -> bool { return chr == '<' || chr == '^' || chr == '>'; };

        /* Save the align type */
        const auto save_align = [&flags = this->flags, set_flag](
            const char align
        ) noexcept -> void {
            switch (align) {
                case '<': set_flag(uint8_t(Align::LEFT), ALIGN_SHIFT); break;
                case '^': set_flag(uint8_t(Align::CENTER), ALIGN_SHIFT); break;
                case '>': set_flag(uint8_t(Align::RIGHT), ALIGN_SHIFT); break;
                default: throw StaticFormatterException("Invalid align char");
            }
        };

        /* Check for the align with default fill */
        if (is_align_char(string_ptr[0])) {
            save_align(string_ptr[0]);
            if (++string_ptr >= string_end) return;
        }

        /* Check for the align with fill */
        else if (string_ptr + 1 < string_end
                 && is_align_char(string_ptr[1])) {
            fill = string_ptr[0];
            save_align(string_ptr[1]);
            string_ptr += 2;
            if (string_ptr >= string_end) return;
        }
    }

    /* Check for the sign */
    if (*string_ptr == '+' || *string_ptr == '-' || *string_ptr == ' ') {
        if (*string_ptr == '+')
            set_flag(uint8_t(Sign::POSITIVE), SIGN_SHIFT);
        else if (*string_ptr == '-')
            set_flag(uint8_t(Sign::NEGATIVE), SIGN_SHIFT);
        else if (*string_ptr == ' ')
            set_flag(uint8_t(Sign::SPACE), SIGN_SHIFT);
        if (++string_ptr >= string_end) return;
    }

    /* Check for the prefix */
    if (*string_ptr == '#') {
        set_flag(uint8_t(true), PREFIX_SHIFT);
        if (++string_ptr >= string_end) return;
    }

    /* Check for the zero */
    if (*string_ptr == '0') {
        set_flag(uint8_t(true), ZERO_SHIFT);
        if (++string_ptr >= string_end) return;
    }

    /* Function to check for the dynamic numeric parameters
     * @returns LITERAL if there is a static numeric value
     *          ARGUMENT if there is a dynamic argument value
     *          NONE if there is not a valid parameter */
    const auto check_numeric_or_dynamic = [](const char chr)
    noexcept -> DynArgType {
        if (chr >= '0' && chr <= '9') return DynArgType::LITERAL;
        if (chr == '{') return DynArgType::ARGUMENT;
        return DynArgType::NONE;
    };

    /* Function to parse the literal or dynamic parameter
     * Sets the pointer after the paramter */
    const auto parse_numeric_or_dynamic = [&string_ptr, string_end](
        const DynArgType dyn_arg_type
    ) noexcept -> uint32_t {
        /* If there is an argument type, skip the '{' char */
        if (dyn_arg_type == DynArgType::ARGUMENT) ++string_ptr;

        /* Do not read after the end */
        if (string_ptr >= string_end)
            throw StaticFormatterException("Invalid parameter string");

        /* Convert the string to the uint32
         * (Get 0 when it is an empty {} sequence)
         * And save the end of the param */
        bool overflow;
        uint32_t result = base::stoi<uint32_t>(
            string_ptr, size_t(string_end - string_ptr),
            string_ptr, overflow
        );

        /* Check for the overflow */
        if (overflow)
            throw StaticFormatterException("Too large paramter value");

        /* If there is an argument type, skip the '}' char */
        if (dyn_arg_type == DynArgType::ARGUMENT) {
            if (*string_ptr != '}')
                throw StaticFormatterException("Invalid paramter string");
            ++string_ptr;
        }

        /* Return the result */
        return result;
    };

    /* Check for the width */
    if (DynArgType arg_type = check_numeric_or_dynamic(*string_ptr);
        arg_type != DynArgType::NONE) {
        width = SetDynArg(arg_type, parse_numeric_or_dynamic(arg_type));
        if (string_ptr >= string_end) return;
    }

    /* Check for the precision */
    if (*string_ptr == '.' && string_ptr + 1 < string_end) {
        ++string_ptr;
        if (DynArgType arg_type = check_numeric_or_dynamic(*string_ptr);
            arg_type != DynArgType::NONE) {
            precision = SetDynArg(arg_type, parse_numeric_or_dynamic(arg_type));
            if (string_ptr >= string_end) return;
        }
    }

    /* Check for the type */
    switch (*string_ptr) {
        case 'd':
        case 'b': case 'B':
        case 'o':
        case 'x': case 'X':
        case 'c':
        case 'f': case 'F':
        case 'e': case 'E':
        case 'g': case 'G':
        case 'a': case 'A':
        case 's':
        case 'p': case 'P':
            type = *string_ptr;
            if (++string_ptr >= string_end) return;
            break;
        default:
            throw StaticFormatterException("Invalid parameter type");
    };

    /* Check for the end of the parameter specification */
    if (string_ptr != string_end)
        throw StaticFormatterException("Unknown paramter specification");
}

template <size_t N>
inline StaticFormatter<N>::substitution_t::Spec::DynArgType
StaticFormatter<N>::substitution_t::Spec::GetWidthType() const
noexcept { return GetDynArgType(width); }

template <size_t N>
inline uint32_t StaticFormatter<N>::substitution_t::Spec::GetWidth() const
noexcept { return GetDynArgValue(width); }

template <size_t N>
inline StaticFormatter<N>::substitution_t::Spec::DynArgType
StaticFormatter<N>::substitution_t::Spec::GetPrecisionType() const
noexcept { return GetDynArgType(precision); }

template <size_t N>
inline uint32_t StaticFormatter<N>::substitution_t::Spec::GetPrecision() const
noexcept { return GetDynArgValue(precision); }

template <size_t N>
inline StaticFormatter<N>::substitution_t::Spec::Align
StaticFormatter<N>::substitution_t::Spec::GetAlign() const
noexcept { return Align((flags & ALIGN_MASK) >> ALIGN_SHIFT); }

template <size_t N>
inline StaticFormatter<N>::substitution_t::Spec::Sign
StaticFormatter<N>::substitution_t::Spec::GetSign() const
noexcept { return Sign((flags & SIGN_MASK) >> SIGN_SHIFT); }

template <size_t N>
inline bool StaticFormatter<N>::substitution_t::Spec::GetPrefix() const
noexcept { return bool((flags & PREFIX_MASK) >> PREFIX_SHIFT); }

template <size_t N>
inline bool StaticFormatter<N>::substitution_t::Spec::GetZero() const
noexcept { return bool((flags & ZERO_MASK) >> ZERO_SHIFT); }

template <size_t N>
consteval uint32_t StaticFormatter<N>::substitution_t::Spec::SetDynArg(
    const DynArgType arg_type, const uint32_t value
) noexcept { return (uint32_t(arg_type) << 30) | value; }

template <size_t N>
inline StaticFormatter<N>::substitution_t::Spec::DynArgType
StaticFormatter<N>::substitution_t::Spec::GetDynArgType(
    const uint32_t spec
) noexcept { return DynArgType(spec >> 30); }

template <size_t N>
inline uint32_t StaticFormatter<N>::substitution_t::Spec::GetDynArgValue(
    const uint32_t spec
) noexcept {
    static constexpr uint32_t MASK = (uint32_t(0x1) << 30) - 1;
    return spec & MASK;
}

template <size_t N>
template <typename T>
requires (std::is_integral_v<T>)
[[nodiscard]]
inline size_t StaticFormatter<N>::substitution_t::ParseInteger(
    char* buffer, size_t size, const T integer
) const noexcept {
    /* Get the unsigned type */
    using unsigned_t = std::make_unsigned_t<T>;

    /* Save the result size here */
    size_t result_size = 0;

    /* Lambda for writing to the buffer */
    const auto buf_write = [&result_size, &buffer, &size](const char chr)
        noexcept -> void {
            /* Increase the result size (in all cases) */
            ++result_size;

            /* If we can to write */
            if (size > 0) {
                /* Write the data */
                *buffer = chr;

                /* Update the buffer ptr and the buffer size */
                ++buffer;
                --size;
            }
        };

    /* Save the absolute value here */
    unsigned_t abs_value = (unsigned_t)integer;

    /* For the negative signed integers,
     * Write the minus, and make the abs_value absolute */
    if constexpr (std::is_signed_v<T>) {
        if (integer < 0) {
            abs_value = unsigned_t(0) - abs_value;
            buf_write('-');
        }
    }

    /* Get the alphabet */
    const char* const alphabet = ALPHABET_LOWERCASE;

    /* Get the number system base */
    const unsigned_t base = 10;

    /* Handle the decimal number system */
    if (base == 10) {
        /* Get the max divisor */
        unsigned_t divisor = 1;
        while (divisor <= abs_value / base)
            divisor *= base;

        /* Write digits to the buffer, char by char */
        for (;;) {
            /* Get the digit */
            const unsigned_t digit = unsigned_t(abs_value / divisor);

            /* Write the char to the buffer */
            buf_write(alphabet[digit]);

            /* Update the absolute value */
            abs_value %= divisor;

            /* Check for the divisor */
            if (divisor == 1) break;

            /* Update the divisor */
            divisor /= base;
        }
    }

    /* Handle other number systems */
    else {
        /* Get the number of bits for one digit */
        unsigned_t bits = 0;
        for (unsigned_t i = base; i > 1; i >>= 1) ++bits;

        /* Create the mask for the absolute value */
        const unsigned_t mask = unsigned_t(base) - 1;

        /* Find the offset of the first digit */
        unsigned_t offset = 0;
        for (unsigned_t probe = abs_value; probe >= base; offset += bits)
            probe >>= bits;

        /* Write digits to the buffer, char by char */
        for (;;) {
            /* Get the digit */
            const unsigned_t digit = unsigned_t((abs_value >> offset) & mask);

            /* Write the char to the buffer */
            buf_write(alphabet[digit]);

            /* Break on offset is zero */
            if (offset == 0) break;

            /* Update the offset */
            offset -= bits;
        }
    }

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
    return 0;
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
    base::memcpy(buffer, string, copy_size);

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
    /* If we can, write the char to the buffer */
    if (size > 0) *buffer = chr;

    /* We just wrote excacply one byte, so return 1 */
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
    base::memcpy(buffer, string, copy_size);

    /* Return the string length (even if we didn't copy it all) */
    return length;
}

template <size_t N>
size_t StaticFormatter<N>::substitution_t::ParsePointer(
    char* buffer, size_t size, const uintptr_t value
) const noexcept {
    /* Save the result size here */
    size_t result_size = 0;

    /* Lambda for writing to the buffer */
    const auto buf_write = [&result_size, &buffer, &size](const char chr)
        noexcept -> void {
            /* Increase the result size (in all cases) */
            ++result_size;

            /* If we can to write */
            if (size > 0) {
                /* Write the data */
                *buffer = chr;

                /* Update the buffer ptr and the buffer size */
                ++buffer;
                --size;
            }
        };

    /* Write the prefix to the lambda */
    buf_write('0');
    buf_write('x');

    /* Get the alphabet */
    const char* const alphabet = ALPHABET_LOWERCASE;

    /* Get the number system base */
    const uintptr_t base = 16;

    /* Get the number of bits for one digit */
    uintptr_t bits = 0;
    for (uintptr_t i = base; i > 1; i >>= 1) ++bits;

    /* Create the mask for the absolute value */
    const uintptr_t mask = uintptr_t(base) - 1;

    /* Find the offset of the first digit */
    uintptr_t offset = 0;
    for (uintptr_t probe = value; probe >= base; offset += bits)
        probe >>= bits;

    /* Write digits to the buffer, char by char */
    for (;;) {
        /* Get the digit */
        const uintptr_t digit = (value >> offset) & mask;

        /* Write the char to the buffer */
        buf_write(alphabet[digit]);

        /* Break on offset is zero */
        if (offset == 0) break;

        /* Update the offset */
        offset -= bits;
    }

    /* Return the result size
     * (even if we didn't write the full to the buffer) */
    return result_size;
}

template <size_t N>
consteval StaticFormatter<N>::string_t::string_t(
    const char* string_ptr, size_t size
) noexcept {
    /* Temporary save the string here */
    Array<char> result_string(size);

    /* Save the string */
    for (const char* const end = string_ptr + size;;) {
        /* Try to find the escaped braces */
        const char* const brace =
            base::strnpbrk(string_ptr, size_t(end - string_ptr), "{}");

        /* If there is no brace in the string */
        if (brace == nullptr) {
            /* Save the string and exit */
            result_string.Push(string_ptr, size_t(end - string_ptr));
            break;
        }

        /* We don't need to check for the next brace.
         * Save the string until the brace char */
        result_string.Push(string_ptr, size_t(brace - string_ptr) + 1);

        /* Skip the next brace char */
        string_ptr = brace + 2;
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
    /* Get the copy size */
    const size_t copy_size = base::min(size, stringSize);

    /* Write the string to the buffer */
    if (copy_size > 0) base::memcpy(buffer, string, copy_size);

    /* Return the copy size */
    return copy_size;
}

} // namespace base::detail
