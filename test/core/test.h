#pragma once

#include "core/group.h"
#include "core/macro.h"
#include "core/options.h"
#include "core/registrar.h"
#include "core/report.h"
#include "core/test_case.h"
#include <exception>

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

int32_t run(int32_t argc, const char* const argv[]) noexcept;

inline int32_t run(const int32_t argc, const char* const argv[]) noexcept {
    /* Parse the arguments */
    const detail::Options options = detail::parse_args(argc, argv);

    /* Handle the error */
    if (options.error != nullptr) {
        (void)(fprintf(stderr, "[Error] Invalid argument: %s", options.error));
        return -1;
    }

    /* Handle the help argument */
    if (options.help) return detail::print_help();

    /* Handle the list argument */
    if (options.list) return detail::print_list();

    /* Handle the color argument */
    detail::set_color(
        options.color == detail::Options::AUTO ? (bool)ISATTY(FILENO(stdout)) :
        options.color == detail::Options::ALWAYS
    );

    /* Loop through the groups */
    for (const detail::Group* group = detail::Group::Head();
         group != nullptr;
         group = group->Next()) {
        /* Print the group name */
         detail::prereport_group(group);

        /* Loop through the tests in this group */
        for (const detail::TestCase* test = group->Tests();
             test != nullptr;
             test = test->next) {
            /* Print the test name */
             detail::prereport_test(test);

            /* Run the test */
            try { test->func(); }
            catch (const std::exception& e) { detail::report_exception(e); }
            catch (...) { detail::report_exception(); }

            /* Print the test case name */
            detail::report_test(test);
        }

        /* Print the group name */
        detail::report_group(group);
    }

    /* Print the summary */
    detail::report_summary();

    /* Reset the color */
    printf("%s\n", detail::color_reset);

    /* Return the success code */
    return detail::total_checks_failed == 0 ? 0 : -1;
}

}  // namespace test
