CMAKE_MINIMUM_REQUIRED(VERSION 3.25)
PROJECT(Bragi)

# Include settings
INCLUDE(cmake/compile_options.cmake)
INCLUDE(cmake/cxx_standart.cmake)
INCLUDE(cmake/debug_release.cmake)
INCLUDE(cmake/strict_warnings.cmake)

# Search header files in the 'src' directory
INCLUDE_DIRECTORIES(src)

# Add the executable
ADD_EXECUTABLE(Bragi src/main.cpp)

# Link libraries
TARGET_LINK_LIBRARIES(Bragi
    avcodec
    avformat
    avutil
    crypto
    dpp
    opus
    ssl
    swresample
    swscale
)
