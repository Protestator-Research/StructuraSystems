# Regenerates the C++ parser in ../generated from the grammar. Only needed after a change of the .g4 files.
#   cmake -DANTLR_JAR=<path>/antlr4-4.13.2-complete.jar -P mermaid/grammar/regenerate.cmake
# The jar version must match the version of the ANTLR C++ runtime.

if(NOT ANTLR_JAR)
    message(FATAL_ERROR "Pass the ANTLR tool: cmake -DANTLR_JAR=<antlr4-complete.jar> -P regenerate.cmake")
endif()
get_filename_component(ANTLR_JAR "${ANTLR_JAR}" ABSOLUTE)
find_program(JAVA_EXECUTABLE java REQUIRED)

set(GRAMMAR_DIR "${CMAKE_CURRENT_LIST_DIR}")
set(GENERATED_DIR "${GRAMMAR_DIR}/../generated")
file(MAKE_DIRECTORY "${GENERATED_DIR}")

# Run inside the grammar folder with relative paths: the generated files must not contain paths of this machine.
foreach(grammar MermaidSequenceLexer.g4 MermaidSequenceParser.g4 MermaidClassLexer.g4 MermaidClassParser.g4
        MermaidStateLexer.g4 MermaidStateParser.g4 MermaidFlowchartLexer.g4 MermaidFlowchartParser.g4
        MermaidErLexer.g4 MermaidErParser.g4)
    execute_process(
            COMMAND "${JAVA_EXECUTABLE}" -jar "${ANTLR_JAR}" -Dlanguage=Cpp
                    -package StructuraSystems::Mermaid -no-listener -no-visitor -Xexact-output-dir
                    -lib ../generated -o ../generated ${grammar}
            WORKING_DIRECTORY "${GRAMMAR_DIR}"
            RESULT_VARIABLE result)
    if(NOT result EQUAL 0)
        message(FATAL_ERROR "ANTLR failed for ${grammar}")
    endif()
endforeach()

file(GLOB intermediate "${GENERATED_DIR}/*.interp" "${GENERATED_DIR}/*.tokens")
if(intermediate)
    file(REMOVE ${intermediate})
endif()
