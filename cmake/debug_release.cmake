IF (CMAKE_BUILD_TYPE STREQUAL "Debug")
    ADD_COMPILE_OPTIONS(
        -g3 -O0
        -fsanitize=address,undefined,leak
        -fno-omit-frame-pointer
        -fdiagnostics-color=always
    )
    ADD_LINK_OPTIONS(
        -fsanitize=address,undefined,leak
    )
    SET(CMAKE_EXPORT_COMPILE_COMMANDS ON)
ELSE ()
    ADD_COMPILE_OPTIONS(
        -g0 -O3
        -Winline
        -fdevirtualize-at-ltrans
        -ffast-math
        -ffinite-math-only
        -finline-functions
        -finline-limit=99999999999999
        -finline-small-functions
        -fipa-pta
        -fno-math-errno
        -fno-rtti
        -fomit-frame-pointer
        -funroll-loops
        -funsafe-math-optimizations
        --inline-limit=99999999999999
        --param large-stack-frame=2147483647
        --param large-stack-frame-growth=2147483647
        --param max-inline-insns-auto=2147483647
        --param max-inline-insns-single=2147483647
    )
    ADD_LINK_OPTIONS(
        -s
        -O3
        -static
        -fdevirtualize-at-ltrans
        -ffast-math
        -fipa-pta
        -Wl,--gc-sections
        -Wl,-O1
    )
ENDIF ()
