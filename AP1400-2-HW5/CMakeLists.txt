cmake_minimum_required(VERSION 3.13)
project(AP)

set(CMAKE_CXX_STANDARD 20)

# 1. 寻找 GTest (系统已安装)
find_package(GTest REQUIRED)

find_package(FTXUI REQUIRED)
# 2. 引入 FetchContent 并下载 ftxui
# include(FetchContent)
# FetchContent_Declare(
#   ftxui
#   GIT_REPOSITORY https://github.com/ArthurSonzogni/FTXUI
#   GIT_TAG main
# )
# FetchContent_MakeAvailable(ftxui)

# 3. 包含头文件目录
include_directories(include/)

# 4. 生成可执行文件
add_executable(main
        src/main.cpp
        src/unit_test.cpp
        src/espresso_based.cpp
        src/cappuccino.cpp
        src/mocha.cpp
)

# 5. 链接所有库
target_link_libraries(main
        GTest::GTest
        GTest::Main
        GTest::gmock
        GTest::gmock_main
        ftxui::screen
        ftxui::dom
        ftxui::component
)
