cmake_minimum_required(VERSION 3.20)
project(OS_Lab_5 C)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(SRC ${CMAKE_SOURCE_DIR}/src/main)

add_library(common STATIC ${SRC}/common/command.c)
target_include_directories(common PUBLIC ${SRC})

add_library(lib1 SHARED ${SRC}/lib1.c)
add_library(lib2 SHARED ${SRC}/lib2.c)
set_target_properties(lib1 lib2 PROPERTIES PREFIX "" IMPORT_PREFIX "")

add_executable(program1 ${SRC}/program1.c)
target_link_libraries(program1 PRIVATE common lib1)

add_executable(program2 ${SRC}/program2.c)
target_link_libraries(program2 PRIVATE common)

# program2 loads lib1.dll and lib2.dll at runtime, so it needs them built next to it
add_dependencies(program2 lib1 lib2)

foreach (target common lib1 lib2 program1 program2)
    if (MSVC)
        target_compile_options(${target} PRIVATE /W4 /utf-8)
    else ()
        target_compile_options(${target} PRIVATE -Wall -Wextra)
    endif ()
endforeach ()
