#pragma once

#include "type/nullable.h"
#include "rune/memory.h"
#include "util/class_traits.h"

#include <cstddef>
#include <cstdio>

namespace rune::detail {

template <size_t N>
class Formatter final {
struct Chunk;
public:
    const char* normalized_string = nullptr;

    PREVENT_COPY_AND_MOVE(Formatter);
    consteval Formatter(const char (&format)[N]) noexcept;

    template <typename... Args>
    void Print(Args... args) const noexcept;

private:
    struct Chunk {
        PREVENT_COPY_AND_MOVE(Chunk);
        virtual ~Chunk() noexcept = default;
        virtual const char* Get() noexcept = 0;
    };

    struct Substitution final : Chunk {
        PREVENT_COPY_AND_MOVE(Substitution);
        ~Substitution() noexcept override;

        consteval Substitution(
            const char* sub_ptr, const char* sub_end
        ) noexcept;
    };

    struct String final : Chunk {
        PREVENT_COPY_AND_MOVE(String);
        ~String() noexcept override;

        consteval String(
            const char* ptr, size_t size
        ) noexcept;
    };
};

/********************/
/** Initializations */
/********************/

template <size_t N>
consteval Formatter<N>::Formatter(const char (&format)[N])
noexcept {
    /* Get the string size */
    const size_t size = N - 1;

    /* Count the number for substitutions */
    size_t substitutions_num = 0;
    for (size_t i = 0; i < size; ++i)
        if (format[i] == '{' || format[i + 1] != '{')
            ++substitutions_num;
}

template <size_t N>
template <typename... Args>
inline void Formatter<N>::Print(Args... args) const noexcept {
}

} // namespace rune::detail
