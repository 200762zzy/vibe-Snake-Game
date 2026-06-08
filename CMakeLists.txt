cmake_minimum_required(VERSION 3.16)
project(SnakeGame LANGUAGES C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

if(MSVC)
    add_compile_options(/utf-8)
endif()

# ============================================================
# 游戏核心库：链表 + 蛇逻辑 + 食物逻辑（纯 C，无界面依赖）
# ============================================================
add_library(snake_core
    src/linked_list.c
)
target_include_directories(snake_core PUBLIC include)

# ============================================================
# 测试（使用 Google Test）
# ============================================================
option(BUILD_TESTS "Build unit tests" ON)

if(BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
