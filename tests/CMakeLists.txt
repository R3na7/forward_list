
include(FetchContent)

FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.17.0
)

FetchContent_MakeAvailable(googletest)

add_executable(
    forward_list_test
    assignment_and_iterator_test.cpp
    construction_test.cpp
    interface_test.cpp
    modifiers_test.cpp
    operations_test.cpp
    safety_and_types_test.cpp
    test_helpers.hpp
)

target_link_libraries(
    forward_list_test
    PRIVATE
        forward_list
        GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(forward_list_test)
