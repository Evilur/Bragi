#pragma once

#include "core/group.h"
#include <cstdint>
#include <cstdio>
#include <cstring>

namespace test::detail {

struct Options {
    PREVENT_COPY_ALLOW_MOVE(Options);

    Options() noexcept = default;
    ~Options() noexcept = default;

    bool help           = false;
    bool list           = false;
    enum : uint8_t { AUTO, ALWAYS, NEVER } color = AUTO;
    const char* filter  = nullptr;
    const char* error   = nullptr;
} __attribute__((aligned(32)));

Options parse_args(int32_t argc, const char* const argv[]);

int32_t print_help() noexcept;

int32_t print_list() noexcept;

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
        auto arg_equal = [&arg](const char* const flag)
            constexpr noexcept -> bool { return strcmp(arg, flag) == 0; };
        auto arg_starts_with = [&arg](const char* const flag)
            constexpr noexcept -> bool {
                return strncmp(arg, flag, strlen(flag)) == 0;
            };

        /* Check for the argument */
        if (arg_equal("-h") || arg_equal("--help"))
            options.help = true;
        else if (arg_equal("-l") || arg_equal("--list"))
            options.list = true;
        else if (arg_starts_with("--color=")) {
            /* Get the pointer to value */
            const char* const value = strchr(arg, '=');
            if (value == nullptr) { options.error = arg; break; }

            /* Handle the value and return it */
            arg = value + 1;
            if (arg_equal("always")) options.color = Options::ALWAYS;
            else if (arg_equal("never")) options.color = Options::NEVER;
            else if (arg_equal("auto")) options.color = Options::AUTO;
            else { options.error = arg; break; }
        } else if (arg_starts_with("--filter=")) {
            /* Get the pointer to value */
            const char* const value = strchr(arg, '=');
            if (value == nullptr) { options.error = arg; break; }

            /* Return the pointer to value */
            options.filter = value + 1;
        } else { options.error = arg; break; }
    }

    /* Return the result */
    return options;
}

inline int32_t print_help() noexcept {
    puts("\
Usage:\n\
  ./Test [Options]\n\
Description:\n\
  A C++ testing framework for writing, running, and managing tests.\n\
  Provides test organization, assertion handling, and detailed test reports.\n\
Options:\n\
  -h, --help              Show this help message and exit\n\
  -l, --list              List all the test groups and exit\n\
      --filter=A,B        Run only these groups (name or glob, e.g. 'Net*')\n\
      --color[=WHEN]      When to color the output. Acceptable values:\n\
                          auto (default), always, never\n\
Examples:\n\
  ./Test --color=always\n\
  ./Test -l\n\
  ./test --filter=Net*,Math");
    return 0;
}

inline int32_t print_list() noexcept {
    /* Loop through the groups */
    bool is_empty = true;
    for (const Group* group = Group::Head();
         group != nullptr;
         group = group->Next(), is_empty = false) {
        /* Print the header */
        if (is_empty) printf("Available test groups:");

        /* Print the group name */
        printf("\n - %s", group->name);
    }

    /* For empty tests */
    if (is_empty) {
        printf("There are no test groups");
        return -1;
    }

    /* Return the success code */
    return 0;
}

} // namespace test::detail
