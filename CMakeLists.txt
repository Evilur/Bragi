CMAKE_MINIMUM_REQUIRED(VERSION 3.25)
PROJECT(Bragi)

# Include settings
FILE(GLOB CMAKE_MODULES "${CMAKE_CURRENT_SOURCE_DIR}/cmake/*.cmake")
FOREACH(MODULE_FILE IN LISTS CMAKE_MODULES)
    INCLUDE(${MODULE_FILE})
ENDFOREACH()

# Search header files in the 'src' and 'test' directories
INCLUDE_DIRECTORIES(src test)

# Add the executable
ADD_EXECUTABLE(Bragi src/main.cpp)

# Add tests
FILE(GLOB UNIT_TESTS "${CMAKE_CURRENT_SOURCE_DIR}/test/unit/*.cpp")
ADD_EXECUTABLE(Test test/main.cpp ${UNIT_TESTS})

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
