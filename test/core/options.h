#pragma once

#include <cstdint>
#include <cstdio>
#include <cstring>

namespace test::detail {

struct Options {
    bool help           = false;
    bool list           = false;
    const char* filter  = nullptr;
    const char* color   = nullptr;
    const char* error   = nullptr;
};

Options parse_args(const int32_t argc, const char* argv[]);

int32_t print_help() noexcept;

inline Options parse_args(
    const int32_t argc, const char* const argv[]
) {
    /* Object to return */
    Options options;

    /* Loop through the arguments */
    for (int32_t i = 1; i < argc; ++i) {
        /* Get the argument */
        const char* arg = argv[i];

        /* Lambda to compare the argument with flags */
        auto arg_equal = [arg](const char* const flag)
            constexpr noexcept -> bool { return strcmp(arg, flag) == 0; };

        /* Check for the argument */
        if (arg_equal("-h") || arg_equal("--help"))
            options.help = true;
        else if (arg_equal("-l") || arg_equal("--list"))
            options.list = true;
        else if (arg_equal("--filter")) {
            const char* const value = strchr(arg, '=');
            if (value == nullptr) { options.error = arg; break; }
            options.filter = value + 1;
        } else if (arg_equal("--color")) {
            const char* const value = strchr(arg, '=');
            if (value == nullptr) { options.error = arg; break; }
            options.color = value + 1;
        } else { options.error = arg; break; }
    }

    /* Return the result */
    return options;
}

inline int32_t print_help() noexcept {
    puts(
        "Usage:"
        "  ./Test [Options]\n"
        "Description:\n"
        "  A C++ testing framework for writing, running, and managing tests.\n"
        "  Provides test organization, assertion handling, and detailed test reports.\n"
        "Options:\n"
        "  -h, --help              Show this help message and exit\n"
        "  -l, --list              List all the test groups and exit\n"
        "      --filter=A,B        Run only these groups (name or glob, e.g. 'Net*')\n"
        "      --color[=WHEN]      When to color the output. Acceptable values:\n"
        "                          auto (default), always, never\n"
        "Examples:\n"
        "  ./Test --color=always\n"
        "  ./Test -l\n"
        "  ./test --filter=Net*,Math"
    );
    return 0;
}

} // namespace test::detail
