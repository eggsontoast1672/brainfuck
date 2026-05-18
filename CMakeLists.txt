cmake_minimum_required(VERSION 3.30)

project(Brainfuck LANGUAGES C)

add_executable(bf src/compile.c src/interpret.c src/main.c)

set_property(TARGET bf PROPERTY C_COMPILER clang)
set_property(TARGET bf PROPERTY C_EXTENSIONS OFF)
set_property(TARGET bf PROPERTY C_STANDARD 99)
