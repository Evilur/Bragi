#pragma once

#include "util/simd.h"

#include <cstdint>
#include <cstring>
#include <string_view>

class String final {
public:
    constexpr String() noexcept;

    constexpr explicit String(uint64_t string_len);

    template <typename T,
        std::enable_if_t<std::is_same_v<T, const char*> ||
        std::is_same_v<T, char*>, int> = 0>
    constexpr String(T string);

    template <uint32_t N>
    constexpr String(const char (&string)[N]);

    constexpr String(const char* string, uint64_t string_len);

    constexpr String(const String& other);

    constexpr String& operator=(const String& other);

    constexpr String(String&& other) noexcept;

    constexpr String& operator=(String&& other) noexcept;

    constexpr ~String() noexcept;

    [[nodiscard]]
    constexpr String operator+(char symbol) const;

    [[nodiscard]]
    constexpr String operator+(const char* string) const;

    [[nodiscard]]
    constexpr bool operator==(const String& other) const noexcept;

    template <typename T,
        std::enable_if_t<std::is_same_v<T, const char*> ||
        std::is_same_v<T, char*>, int> = 0>
    [[nodiscard]]
    constexpr bool operator==(T other) const noexcept;

    template <uint32_t N>
    [[nodiscard]]
    constexpr bool operator==(const char (&other)[N]) const noexcept;

    [[nodiscard]]
    constexpr bool operator!=(const String& other) const noexcept;

    template <typename T,
        std::enable_if_t<std::is_same_v<T, const char*> ||
        std::is_same_v<T, char*>, int> = 0>
    [[nodiscard]]
    constexpr bool operator!=(T other) const noexcept;

    template <uint32_t N>
    [[nodiscard]]
    constexpr bool operator!=(const char (&other)[N]) const noexcept;

    [[nodiscard]]
    constexpr operator const char*() const noexcept;

    [[nodiscard]]
    constexpr operator char*() const noexcept;

    [[nodiscard]]
    constexpr operator std::string_view() const noexcept;

    [[nodiscard]]
    constexpr uint32_t Length() const noexcept;

    [[nodiscard]]
    constexpr bool IsEmpty() const noexcept;

    constexpr void ToLower() noexcept;

    constexpr void ToUpper() noexcept;

    [[nodiscard]]
    constexpr const char* CStr() const noexcept;

private:
    char* _string;
    uint32_t _len;

public:
    template<typename... Args>
    [[nodiscard]]
    static String Format(const char* format, Args... args);

    template <typename T>
    [[nodiscard]]
    static constexpr T ToInt(const char* string, bool& overflow) noexcept;

    template <typename T>
    [[nodiscard]]
    static constexpr T ToInt(
        const char* string, const char*& after_ptr, bool& overflow
    ) noexcept;

    template <typename T>
    [[nodiscard]]
    static constexpr T ToInt(
        const char* string, uint32_t len, bool& overflow
    ) noexcept;

    template <typename T>
    [[nodiscard]]
    static constexpr T ToInt(
        const char* string, uint32_t len,
        const char*& after_ptr, bool& overflow
    ) noexcept;

    template <typename T>
    [[nodiscard]]
    static constexpr T HexToInt(const char* string, bool& overflow) noexcept;

    template <typename T>
    [[nodiscard]]
    static constexpr T HexToInt(
        const char* string, const char*& after_ptr, bool& overflow
    ) noexcept;

    template <typename T>
    [[nodiscard]]
    static constexpr T HexToInt(
        const char* string, uint32_t len, bool& overflow
    ) noexcept;

    template <typename T>
    [[nodiscard]]
    static constexpr T HexToInt(
        const char* string, uint32_t len,
        const char*& after_ptr, bool& overflow
    ) noexcept;

    [[nodiscard]]
    static constexpr int32_t Compare(const char* x1, const char* x2) noexcept;

    [[nodiscard]]
    static constexpr int32_t Compare(
        const char* x1, const char* x2, uint32_t len
    ) noexcept;

    [[nodiscard]]
    static constexpr bool Equal(const char* x1, const char* x2) noexcept;

    [[nodiscard]]
    static constexpr bool Equal(
        const char* x1, const char* x2, uint32_t len
    ) noexcept;

    [[nodiscard]]
    static constexpr bool EqualIgnoreCase(
        const char* x1, const char* x2
    ) noexcept;

    [[nodiscard]]
    static constexpr bool EqualIgnoreCase(
        const char* x1, const char* x2, uint32_t len
    ) noexcept;

    [[nodiscard]]
    static constexpr uint32_t Length(const char* string) noexcept;

private:
    template <typename T, uint32_t Base>
    [[nodiscard]]
    static constexpr T ToIntBase(
        const char*& string, bool& overflow
    ) noexcept;

    template <typename T, uint32_t Base>
    [[nodiscard]]
    static constexpr T ToIntBase(
        const char*& string, uint32_t len, bool& overflow
    ) noexcept;

    static constexpr void Copy(
        char* const dest, const char* const src, const uint32_t size
    ) noexcept;
};

inline constexpr String::String() noexcept : _string(nullptr), _len(0) { }

inline constexpr String::String(const uint64_t string_len) :
    _string(new char[string_len + 1]), _len(string_len) {
    _string[string_len] = '\0';
}

template <typename T,
    std::enable_if_t<std::is_same_v<T, const char*> ||
    std::is_same_v<T, char*>, int>>
inline constexpr String::String(const T string)
    : String(string, string != nullptr ? Length(string) : 0) { }

template <uint32_t N>
inline constexpr String::String(const char (&string)[N])
: String(string, N - 1) { }

inline constexpr String::String(const char* string, const uint64_t string_len)
    : String(string_len) {
    if (string != nullptr) Copy(_string, string, string_len);
}

inline constexpr String::String(const String& other) :
    _string(new char[other._len + 1]), _len(other._len) {
    /* Assign a new data */
    Copy(_string, other._string, other._len);
    _string[_len] = '\0';
}

inline constexpr String& String::operator=(const String& other) {
    /* Self-assignment check */
    if (this == &other) return *this;

    /* Delete previous data */
    delete[] _string;

    /* Nullptr check */
    if (other._string == nullptr) {
        /* Assign an empty string */
        _string = new char[1];
        _string[0] = '\0';
        _len = 0;
    } else {
        /* Assign a new data */
        _string = new char[other._len + 1];
        Copy(_string, other._string, other._len + 1);
        _len = other._len;
    }

    return *this;
}

inline constexpr String::String(String&& other) noexcept :
    _string(other._string), _len(other._len) {
    other._string = nullptr;
    other._len = 0;
}

inline constexpr String& String::operator=(String&& other) noexcept {
    /* Self-move check */
    if (this == &other) return *this;

    /* Delete previous data */
    delete[] _string;

    /* Assign a new data */
    _string = other._string;
    _len = other._len;

    /* Null the old object */
    other._string = nullptr;
    other._len = 0;
    return *this;
}

inline constexpr String String::operator+(const char symbol) const {
    String result(_string, _len + 1);
    result._string[_len] = symbol;
    return result;
}

inline constexpr String String::operator+(const char* const other) const {
    /* Nullptr check */
    if (other == nullptr) return String(_string, _len);

    const uint64_t other_len = Length(other);
    String result(_len + other_len);
    Copy(result._string, _string, _len);
    Copy(result._string + _len, other, other_len);
    return result;
}

inline constexpr bool String::operator==(const String& other) const noexcept {
    return _len == other._len && Equal(_string, other._string, _len);
}

template <typename T,
    std::enable_if_t<std::is_same_v<T, const char*> ||
    std::is_same_v<T, char*>, int>>
inline constexpr bool String::operator==(const T other) const
noexcept { return Equal(_string, other); }

template <uint32_t N>
inline constexpr bool String::operator==(const char (&other)[N]) const
noexcept { return _len == N - 1 && Equal(_string, other, N - 1); }

inline constexpr bool String::operator!=(const String& other) const noexcept {
    return _len != other._len || !Equal(_string, other._string, _len);
}

template <typename T,
    std::enable_if_t<std::is_same_v<T, const char*> ||
    std::is_same_v<T, char*>, int>>
inline constexpr bool String::operator!=(const T other) const
noexcept { return !Equal(_string, other); }

template <uint32_t N>
inline constexpr bool String::operator!=(const char (&other)[N]) const
noexcept { return _len != N - 1 || !Equal(_string, other, N - 1); }

inline constexpr String::operator const char*() const
noexcept { return _string; }

inline constexpr String::operator char*() const noexcept { return _string; }

inline constexpr String::operator std::string_view()
const noexcept { return { _string, _len }; }

inline constexpr String::~String() noexcept { delete[] _string; }

inline constexpr uint32_t String::Length() const noexcept { return _len; }

inline constexpr bool String::IsEmpty() const noexcept { return _len == 0; }

inline constexpr void String::ToLower() noexcept {
    for (char* string_ptr = _string,
         * const string_end = _string + _len;
         string_ptr < string_end; ++string_ptr)
        if (*string_ptr >= 'A' && *string_ptr <= 'Z')
            *string_ptr += 'a' - 'A';
}

inline constexpr void String::ToUpper() noexcept {
    for (char* string_ptr = _string,
         * const string_end = _string + _len;
         string_ptr < string_end; ++string_ptr)
        if (*string_ptr >= 'a' && *string_ptr <= 'z')
            *string_ptr -= 'a' - 'A';
}

inline constexpr const char* String::CStr() const noexcept { return _string; }

template <typename T>
inline constexpr T String::ToInt(const char* string, bool& overflow)
noexcept { return ToIntBase<T, 10>(string, overflow); }

template <typename T>
inline constexpr T String::ToInt(
    const char* string, const char*& after_ptr, bool& overflow
) noexcept { return ToIntBase<T, 10>(after_ptr = string, overflow); }

template <typename T>
inline constexpr T String::ToInt(
    const char* string, uint32_t len, bool& overflow
) noexcept { return ToIntBase<T, 10>(string, len, overflow); }

template <typename T>
inline constexpr T String::ToInt(
    const char* string, uint32_t len, const char*& after_ptr, bool& overflow
) noexcept { return ToIntBase<T, 10>(after_ptr = string, len, overflow); }

template <typename T>
inline constexpr T String::HexToInt(
    const char* string, bool& overflow
) noexcept { return ToIntBase<T, 16>(string, overflow); }

template <typename T>
inline constexpr T String::HexToInt(
    const char* string, const char*& after_ptr, bool& overflow
) noexcept { return ToIntBase<T, 16>(after_ptr = string, overflow); }

template <typename T>
inline constexpr T String::HexToInt(
    const char* string, uint32_t len, bool& overflow
) noexcept { return ToIntBase<T, 16>(string, len, overflow); }

template <typename T>
inline constexpr T String::HexToInt(
    const char* string, uint32_t len, const char*& after_ptr, bool& overflow
) noexcept { return ToIntBase<T, 16>(after_ptr = string, len, overflow); }

template <typename... Args>
inline String String::Format(
    const char* const format, Args... args
) {
    String result((uint64_t)snprintf(nullptr, 0, format, args...));
    sprintf(result._string, format, args...);
    return result;
}

inline constexpr int32_t String::Compare(
    const char* x1, const char* x2
) noexcept {
    if consteval {
        while (*x1 && *x1 == *x2) ++x1, ++x2;
        return (unsigned char)*x1 - (unsigned char)*x2;
    }
    return simd::strcmp(
        (const unsigned char*)x1, (const unsigned char*)x2
    );
}

inline constexpr int32_t String::Compare(
    const char* x1, const char* x2, uint32_t len
) noexcept {
    if consteval {
        while (len && *x1 && *x1 == *x2) ++x1, ++x2, --len;
        return len ? (unsigned char)*x1 - (unsigned char)*x2 : 0;
    }
    return simd::strcmp(
        (const unsigned char*)x1, (const unsigned char*)x2, len
    );
}

inline constexpr bool String::Equal(
    const char* x1, const char* x2
) noexcept {
    if (x1 == x2) return true;
    else return Compare(x1, x2) == 0;
}

inline constexpr bool String::Equal(
    const char* x1, const char* x2, uint32_t len
) noexcept {
    if (x1 == x2) return true;
    else return Compare(x1, x2, len) == 0;
}

inline constexpr bool String::EqualIgnoreCase(
    const char* x1, const char* x2
) noexcept {
    if (x1 == x2) return true;
    if (x1 == nullptr || x2 == nullptr) return false;

    for(;; ++x1, ++x2) {
        const unsigned char c1 = (unsigned char)*x1;
        const unsigned char c2 = (unsigned char)*x2;

        if (c1 == c2) {
            if (c1 == '\0') return true;
        } else if (!(((c1 ^ c2) == 0x20) &
                 ((unsigned char)((c1 | 0x20) - 'a') < 26)))
            return false;
    }
}

inline constexpr bool String::EqualIgnoreCase(
    const char* x1, const char* x2, uint32_t len
) noexcept {
    if (len == 0 || x1 == x2) return true;
    if (x1 == nullptr || x2 == nullptr) return false;

    for(; len > 0; ++x1, ++x2, --len) {
        const unsigned char c1 = (unsigned char)*x1;
        const unsigned char c2 = (unsigned char)*x2;

        if (c1 == c2) {
            if (c1 == '\0') return true;
        } else if (!(((c1 ^ c2) == 0x20) &
                 ((unsigned char)((c1 | 0x20) - 'a') < 26)))
            return false;
    }
    return true;
}

inline constexpr uint32_t String::Length(const char* const string) noexcept {
    if consteval {
        uint32_t len = 0;
        while (string[len]) ++len;
        return len;
    } else { return strlen(string); }
}

template <typename T, uint32_t Base>
inline constexpr T String::ToIntBase(
    const char*& string, bool& overflow
) noexcept {
    /* Check for integer */
    static_assert(
        std::is_integral_v<T> && !std::is_same_v<T, bool>,
        "<T> must be an integer type other than bool"
    );
    static_assert(Base == 10 || Base == 16, "Unsupported base");

    /* Get the limit */
    using unsigned_t = std::make_unsigned_t<T>;
    constexpr static unsigned_t max =
        (unsigned_t)std::numeric_limits<T>::max();
    unsigned_t limit = max;

    /* For the signed type */
    bool negative;
    if constexpr (std::is_signed_v<T>) {
        if (*string == '-') { ++string; ++limit; negative = true; }
        else negative = false;
    }

    /* Reset the overflow */
    overflow = false;

    /* Save the result here */
    unsigned_t result = 0;

    for (;; ++string) {
        /* Get the current char */
        unsigned char c = (unsigned char)*string;

        /* Save the digit here */
        uint8_t digit;

        /* Check for the numberic value */
        if (c >= '0' && c <= '9') digit = c - '0';
        else if constexpr (Base == 16) {
            if ((c |= 0x20) >= 'a' && c <= 'f') digit = c - 'a' + 10;
            else break;
        } else break;

        /* Check for the overflow */
        if (result > (limit - digit) / Base) {
            overflow = true;
            break;
        }

        /* Update the result */
        result = result * Base + digit;
    }

    /* If the value is negative */
    if constexpr (std::is_signed_v<T>)
        if (negative)
            return overflow || result == limit ?
                std::numeric_limits<T>::min() :
                -(T)result;

    /* Return the result */
    return overflow ? max : (T)result;
}

template <typename T, uint32_t Base>
inline constexpr T String::ToIntBase(
    const char*& string, uint32_t len, bool& overflow
) noexcept {
    /* Check for integer */
    static_assert(
        std::is_integral_v<T> && !std::is_same_v<T, bool>,
        "<T> must be an integer type other than bool"
    );
    static_assert(Base == 10 || Base == 16, "Unsupported base");

    /* Get the limit */
    using unsigned_t = std::make_unsigned_t<T>;
    constexpr static unsigned_t max =
        (unsigned_t)std::numeric_limits<T>::max();
    unsigned_t limit = max;

    /* For the signed type */
    bool negative;
    if constexpr (std::is_signed_v<T>) {
        if (len > 0 && *string == '-')
        { ++string; ++limit; --len; negative = true; }
        else negative = false;
    }

    /* Reset the overflow */
    overflow = false;

    /* Save the result here */
    unsigned_t result = 0;

    for (; len > 0; ++string, --len) {
        /* Get the current char */
        unsigned char c = (unsigned char)*string;

        /* Save the digit here */
        uint8_t digit;

        /* Check for the numberic value */
        if (c >= '0' && c <= '9') digit = c - '0';
        else if constexpr (Base == 16) {
            if ((c |= 0x20) >= 'a' && c <= 'f') digit = c - 'a' + 10;
            else break;
        } else break;

        /* Check for the overflow */
        if (result > (limit - digit) / Base) {
            overflow = true;
            break;
        }

        /* Update the result */
        result = result * Base + digit;
    }

    /* If the value is negative */
    if constexpr (std::is_signed_v<T>)
        if (negative)
            return overflow || result == limit ?
                std::numeric_limits<T>::min() :
                -(T)result;

    /* Return the result */
    return overflow ? max : (T)result;
}

inline constexpr void String::Copy(
    char* const dest, const char* const src, const uint32_t size
) noexcept {
    if consteval {
        for (uint32_t i = 0; i < size; ++i)
            dest[i] = src[i];
    } else { memcpy(dest, src, size); }
}
