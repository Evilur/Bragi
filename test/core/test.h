#pragma once

#include "core/check.h"
#include "core/group.h"
#include "core/macro.h"
#include "core/options.h"
#include "core/registrar.h"
#include "core/report.h"
#include "core/test_case.h"

#ifdef _WIN32
    #include <io.h>
    #define ISATTY _isatty
    #define FILENO _fileno
#else
    #include <unistd.h>
    #define ISATTY isatty
    #define FILENO fileno
#endif

namespace test {

int32_t run(const int32_t argc, const char* argv[]) noexcept;

inline int32_t run(const int32_t argc, const char* const argv[]) noexcept {
    /* Parse the arguments */
    const detail::Options options = detail::parse_args(argc, argv);

    /* Handle the error */
    if (options.error != nullptr) {
        fprintf(stderr, "[Error] Invalid argument: %s", options.error);
        return -1;
    }

    /* Handle the help argument */
    if (options.help) return detail::print_help();

    /* Handle the list argument */
    if (options.list) return detail::print_list();

    /* Handle the color argument */
    detail::set_color(
        options.color == detail::Options::AUTO   ? ISATTY(FILENO(stdout)) :
        options.color == detail::Options::ALWAYS ? true : false
    );

    /* Print the hello message */
    puts("Start running the tests:");

    /* Loop through the groups */
    for (const detail::Group* group = detail::Group::Head();
         group != nullptr;
         group = group->Next()) {
        /* Save the total failed num */
        uint64_t total_failed_in_group = detail::total_failed;

        /* Loop through the tests in this group */
        for (const detail::TestCase* test = group->Tests();
             test != nullptr;
             test = test->next) {
            /* Save the total failed num */
            uint64_t total_failed_in_test = detail::total_failed;

            /* Run the test */
            test->func();

            /* Print the test case name */
            detail::report_test(
                test->name, total_failed_in_test == detail::total_failed
            );
        }

        /* Print the group name */
        detail::report_group(
            group->name, total_failed_in_group == detail::total_failed
        );
    }

    /* Print the summary */
    detail::report_summary();

    /* Reset the color */
    fputs(detail::color_reset, stdout);

    /* Return the success code */
    return 0;
}

} // name test
