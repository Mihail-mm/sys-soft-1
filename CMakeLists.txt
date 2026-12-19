cmake_minimum_required(VERSION 3.20)
project(spo_lab1 C)
set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

if(WIN32)
    set(FLEX wsl.exe -d Ubuntu -- flex)
    set(BISON wsl.exe -d Ubuntu -- bison)
else()
    find_program(FLEX flex REQUIRED)
    find_program(BISON bison REQUIRED)
endif()

configure_file(grammar/parser.y parser.y COPYONLY)
add_custom_command(OUTPUT generated.c generated.h
    COMMAND ${BISON} -Wall -Werror -d -o generated.c parser.y
    DEPENDS "${CMAKE_CURRENT_BINARY_DIR}/parser.y"
    VERBATIM)

configure_file(grammar/lexer.l lexer.l COPYONLY)
add_custom_command(OUTPUT scanner.c scanner.h
    COMMAND ${FLEX} --header-file=scanner.h -o scanner.c lexer.l
    DEPENDS "${CMAKE_CURRENT_BINARY_DIR}/lexer.l" generated.h
    VERBATIM)

add_library(lang STATIC generated.c generated.h scanner.c scanner.h
    src/parser.c src/ast.c src/ast_builder.c src/tree_writer.c)
target_include_directories(lang PUBLIC include PRIVATE src "${CMAKE_CURRENT_BINARY_DIR}")
add_executable(lab1 src/main.c)
target_link_libraries(lab1 PRIVATE lang)

file(MAKE_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/out")

enable_testing()
add_executable(parser_tests tests/parser_tests.c)
target_link_libraries(parser_tests PRIVATE lang)
add_test(NAME tree COMMAND parser_tests)
file(GLOB examples CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/examples/*.txt")
foreach(input IN LISTS examples)
    get_filename_component(example "${input}" NAME_WE)
    add_test(NAME ${example} COMMAND "${CMAKE_COMMAND}"
        "-DPROGRAM=$<TARGET_FILE:lab1>" "-DINPUT=${input}" "-DNAME=${example}"
        -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/example.cmake")
endforeach()
add_test(NAME dot COMMAND lab1 "${CMAKE_CURRENT_SOURCE_DIR}/examples/demo.txt" demo.dot)
