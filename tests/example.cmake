get_filename_component(dir "${INPUT}" DIRECTORY)
set(expected "${dir}/${NAME}.json")
set(actual "${NAME}.json")
execute_process(COMMAND "${PROGRAM}" "${INPUT}" "${actual}"
    RESULT_VARIABLE status ERROR_VARIABLE diagnostics)

if(NAME STREQUAL "errors" OR NAME STREQUAL "syntax_errors")
    if(NOT status STREQUAL "1" OR NOT diagnostics MATCHES ":[0-9]+:[0-9]+:")
        message(FATAL_ERROR "Expected diagnostics for ${INPUT}, got ${status}: ${diagnostics}")
    endif()
elseif(NOT status STREQUAL "0" OR diagnostics)
    message(FATAL_ERROR "Failed to parse ${INPUT}: ${diagnostics}")
endif()

file(READ "${expected}" reference)
file(READ "${actual}" result)
if(NOT result STREQUAL reference)
    message(FATAL_ERROR "AST mismatch: compare ${expected} and ${CMAKE_CURRENT_BINARY_DIR}/${actual}")
endif()
