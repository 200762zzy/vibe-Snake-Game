include(FetchContent)

FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
)

FetchContent_MakeAvailable(googletest)

# -----------------------------------------------------------
# Phase 1: 链表单元测试
# -----------------------------------------------------------
add_executable(test_linked_list test_linked_list.cpp)
target_link_libraries(test_linked_list PRIVATE snake_core gtest gtest_main)
target_include_directories(test_linked_list PRIVATE ${CMAKE_SOURCE_DIR}/include)
add_test(NAME test_linked_list COMMAND test_linked_list)
