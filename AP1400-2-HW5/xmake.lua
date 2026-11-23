add_rules("mode.debug", "mode.release")

set_languages("c++20")

add_requires("gtest")
add_requires("ftxui")

target("main")
    set_kind("binary")
    add_includedirs("include")
    add_files("src/*.cpp")
    add_packages("gtest", "ftxui")
    add_links("gmock")
