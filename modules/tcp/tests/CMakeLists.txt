cmake_minimum_required(VERSION 3.21)

# Fetch GoogleTest when building standalone
include(FetchContent)
FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG        v1.14.0
    GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(googletest)

add_executable(tcp_tests
    test_tcp_echo.cpp
)
target_link_libraries(tcp_tests
    PRIVATE
        commslib_tcp::commslib_tcp
        GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(tcp_tests)
