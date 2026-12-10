#pragma once

#include "rune/string.h"
#include "rune/memory.h"

#include <cstring>
#include <string_view>

class String final {
public:
    constexpr String() noexcept;

    constexpr explicit String(size_t length) noexcept;

    template <typename T,
        std::enable_if_t<std::is_same_v<T, const char*> ||
        std::is_same_v<T, char*>, int> = 0>
    constexpr String(T string) noexcept;

    template <size_t N>
    constexpr String(const char (&string)[N]) noexcept;

    constexpr String(const char* string, size_t length) noexcept;

    constexpr String(const String& other) noexcept;

    constexpr String& operator=(const String& other) noexcept;

    constexpr String(String&& other) noexcept;

    constexpr String& operator=(String&& other) noexcept;

    constexpr ~String() noexcept;

    [[nodiscard]]
    constexpr String operator+(char symbol) const;

    [[nodiscard]]
    constexpr String operator+(const char* other) const;

    [[nodiscard]]
    constexpr bool operator==(const String& other) const noexcept;

    template <typename T,
        std::enable_if_t<std::is_same_v<T, const char*> ||
        std::is_same_v<T, char*>, int> = 0>
    [[nodiscard]]
    constexpr bool operator==(T other) const noexcept;

    template <size_t N>
    [[nodiscard]]
    constexpr bool operator==(const char (&other)[N]) const noexcept;

    [[nodiscard]]
    constexpr bool operator!=(const String& other) const noexcept;

    template <typename T,
        std::enable_if_t<std::is_same_v<T, const char*> ||
        std::is_same_v<T, char*>, int> = 0>
    [[nodiscard]]
    constexpr bool operator!=(T other) const noexcept;

    template <size_t N>
    [[nodiscard]]
    constexpr bool operator!=(const char (&other)[N]) const noexcept;

    [[nodiscard]]
    constexpr operator const char*() const noexcept;

    [[nodiscard]]
    constexpr operator std::string_view() const noexcept;

    [[nodiscard]]
    constexpr size_t Length() const noexcept;

    [[nodiscard]]
    constexpr bool IsEmpty() const noexcept;

    constexpr void ToLower() noexcept;

    constexpr void ToUpper() noexcept;

    [[nodiscard]]
    constexpr const char* CStr() const noexcept;

private:
    char* _string;
    size_t _length;

public:
    template<typename... Args, size_t N>
    [[nodiscard]]
    static String Format(const char (&format)[N], Args... args) noexcept;
};

constexpr String::String() noexcept : _string(nullptr), _length(0) { }

constexpr String::String(const size_t length) noexcept :
    _string(new char[length + 1]), _length(length) {
    _string[length] = '\0';
}

template <typename T,
    std::enable_if_t<std::is_same_v<T, const char*> ||
    std::is_same_v<T, char*>, int>>
constexpr String::String(const T string)
noexcept : String(string, string != nullptr ? rune::strlen(string) : 0) { }

template <size_t N>
constexpr String::String(const char (&string)[N])
noexcept : String(string, N - 1) { }

constexpr String::String(const char* string, const size_t length)
noexcept : String(length) {
    if (string == nullptr) return;
    rune::memcpy(_string, string, length);
    _string[_length] = '\0';
}

constexpr String::String(const String& other)
noexcept : _string(new char[other._length + 1]), _length(other._length) {
    /* Assign a new data */
    rune::memcpy(_string, other._string, other._length);
    _string[_length] = '\0';
}

constexpr String& String::operator=(const String& other) noexcept {
    /* Self-assignment check */
    if (this == &other) return *this;

    /* Delete previous data */
    delete[] _string;

    /* Nullptr check */
    if (other._string == nullptr) {
        /* Assign an empty string */
        _string = new char[1];
        _string[0] = '\0';
        _length = 0;
    } else {
        /* Assign a new data */
        _string = new char[other._length + 1];
        rune::memcpy(_string, other._string, other._length + 1);
        _length = other._length;
    }

    return *this;
}

constexpr String::String(String&& other) noexcept :
    _string(other._string), _length(other._length) {
    other._string = nullptr;
    other._length = 0;
}

constexpr String& String::operator=(String&& other) noexcept {
    /* Self-move check */
    if (this == &other) return *this;

    /* Delete previous data */
    delete[] _string;

    /* Assign a new data */
    _string = other._string;
    _length = other._length;

    /* Null the old object */
    other._string = nullptr;
    other._length = 0;
    return *this;
}

constexpr String String::operator+(const char symbol) const {
    String result(_string, _length + 1);
    result._string[_length] = symbol;
    return result;
}

constexpr String String::operator+(const char* const other) const {
    /* Nullptr check */
    if (other == nullptr) return String(_string, _length);

    const size_t other_length = strlen(other);
    String result(_length + other_length);
    rune::memcpy(result._string, _string, _length);
    rune::memcpy(result._string + _length, other, other_length);
    return result;
}

constexpr bool String::operator==(const String& other) const noexcept {
    return _length == other._length && rune::strneq(_string, other._string, _length);
}

template <typename T,
    std::enable_if_t<std::is_same_v<T, const char*> ||
    std::is_same_v<T, char*>, int>>
constexpr bool String::operator==(const T other) const
noexcept { return rune::streq(_string, other); }

template <size_t N>
constexpr bool String::operator==(const char (&other)[N]) const
noexcept { return _length == N - 1 && rune::strneq(_string, other, N - 1); }

constexpr bool String::operator!=(const String& other) const noexcept {
    return _length != other._length || !rune::strneq(_string, other._string, _length);
}

template <typename T,
    std::enable_if_t<std::is_same_v<T, const char*> ||
    std::is_same_v<T, char*>, int>>
constexpr bool String::operator!=(const T other) const
noexcept { return !rune::streq(_string, other); }

template <size_t N>
constexpr bool String::operator!=(const char (&other)[N]) const
noexcept { return _length != N - 1 || !rune::strneq(_string, other, N - 1); }

constexpr String::operator const char*() const
noexcept { return _string; }

constexpr String::operator std::string_view()
const noexcept { return { _string, _length }; }

constexpr String::~String() noexcept { delete[] _string; }

constexpr size_t String::Length() const noexcept { return _length; }

constexpr bool String::IsEmpty() const noexcept { return _length == 0; }

constexpr void String::ToLower() noexcept {
    for (char* string_ptr = _string,
         * const string_end = _string + _length;
         string_ptr < string_end; ++string_ptr)
        if (*string_ptr >= 'A' && *string_ptr <= 'Z')
            *string_ptr += 'a' - 'A';
}

constexpr void String::ToUpper() noexcept {
    for (char* string_ptr = _string,
         * const string_end = _string + _length;
         string_ptr < string_end; ++string_ptr)
        if (*string_ptr >= 'a' && *string_ptr <= 'z')
            *string_ptr -= 'a' - 'A';
}

constexpr const char* String::CStr() const noexcept { return _string; }

template <typename... Args, size_t N>
inline String String::Format(
    const char (&format)[N], Args... args
) noexcept {
    ssize_t size = snprintf(nullptr, 0, format, args...);
    if (size < 0) return "Format error";
    String result((size_t)size);
    snprintf(result._string, (size_t)size + 1, format, args...);
    return result;
}
