cmake_minimum_required(VERSION 4.1)
project(KFlat C)

set(CMAKE_C_STANDARD 11)

add_executable(kflat main.c
        include/chunk.h
        include/common.h
        include/compiler.h
        include/debug.h
        include/memory.h
        include/object.h
        include/scanner.h
        include/table.h
        include/value.h
        include/vm.h
        src/chunk.c
        src/compiler.c
        src/debug.c
        src/memory.c
        src/object.c
        src/scanner.c
        src/table.c
        src/value.c
        src/vm.c)

target_include_directories(kflat PRIVATE include)

target_link_libraries(kflat m)