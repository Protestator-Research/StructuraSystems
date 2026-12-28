# Mermaid sequence, class, state and entity relationship diagrams and flowcharts: parser, layout and Qt painting.
# Usable as own project (cmake -S mermaid) and through add_subdirectory(mermaid).
cmake_minimum_required(VERSION 3.21)

if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    project(StructuraMermaid VERSION 0.1.0 LANGUAGES CXX C)
    set(MERMAID_TOP_LEVEL ON)
else()
    set(MERMAID_TOP_LEVEL OFF)
endif()

option(MERMAID_BUILD_QT "Build the Qt painting library (mermaid-qt)" ON)
option(MERMAID_BUILD_TESTS "Build the tests" ${MERMAID_TOP_LEVEL})
option(MERMAID_BUILD_EXAMPLES "Build the command line renderer" ${MERMAID_TOP_LEVEL})
option(MERMAID_WARNINGS_AS_ERRORS "Treat warnings of the own code as errors (GCC/Clang)" ${MERMAID_TOP_LEVEL})

if(NOT COMMAND mermaid_target_defaults)
    function(mermaid_target_defaults target)
        set_target_properties(${target} PROPERTIES
                CXX_STANDARD 20
                CXX_STANDARD_REQUIRED ON
                CXX_EXTENSIONS OFF
                POSITION_INDEPENDENT_CODE ON)
        if(MSVC)
            target_compile_options(${target} PRIVATE /W4 /utf-8)
        else()
            target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic)
            if(MERMAID_WARNINGS_AS_ERRORS)
                target_compile_options(${target} PRIVATE -Werror)
            endif()
        endif()
    endfunction()
endif()

# ---------------------------------------------------------------------------------------------------- core (no Qt)

find_package(antlr4-runtime REQUIRED)
if(TARGET antlr4_shared)
    set(MERMAID_ANTLR_TARGET antlr4_shared)
elseif(TARGET antlr4_static)
    set(MERMAID_ANTLR_TARGET antlr4_static)
else()
    set(MERMAID_ANTLR_TARGET antlr4-runtime::antlr4-runtime)
endif()

set(MERMAID_GENERATED_SOURCES
        generated/MermaidSequenceLexer.cpp
        generated/MermaidSequenceParser.cpp
        generated/MermaidClassLexer.cpp
        generated/MermaidClassParser.cpp
        generated/MermaidStateLexer.cpp
        generated/MermaidStateParser.cpp
        generated/MermaidFlowchartLexer.cpp
        generated/MermaidFlowchartParser.cpp
        generated/MermaidErLexer.cpp
        generated/MermaidErParser.cpp)

add_library(mermaid-core STATIC
        ${MERMAID_GENERATED_SOURCES}
        src/model/Color.cpp
        src/parser/ClassParser.cpp
        src/parser/DiagramBuilder.cpp
        src/parser/FlowParser.cpp
        src/parser/ErParser.cpp
        src/parser/MermaidLexerBase.cpp
        src/parser/Parser.cpp
        src/parser/ParserSupport.cpp
        src/parser/Preprocessor.cpp
        src/parser/StateParser.cpp
        src/parser/Text.cpp
        src/layout/ClassLayout.cpp
        src/layout/DiagramLayoutSupport.cpp
        src/layout/FlowLayout.cpp
        src/layout/FlowShapes.cpp
        src/layout/ErLayout.cpp
        src/layout/GraphLayout.cpp
        src/layout/SequenceLayout.cpp
        src/layout/StateLayout.cpp
        src/layout/TextBlocks.cpp)
add_library(StructuraMermaid::Core ALIAS mermaid-core)
mermaid_target_defaults(mermaid-core)
target_compile_features(mermaid-core PUBLIC cxx_std_20)
target_include_directories(mermaid-core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_include_directories(mermaid-core PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src/parser)
target_include_directories(mermaid-core SYSTEM PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/generated)
target_link_libraries(mermaid-core PRIVATE ${MERMAID_ANTLR_TARGET})

# The generated parser is not held to our warning level.
if(MSVC)
    set_source_files_properties(${MERMAID_GENERATED_SOURCES} PROPERTIES COMPILE_OPTIONS "/W0")
else()
    set_source_files_properties(${MERMAID_GENERATED_SOURCES} PROPERTIES COMPILE_OPTIONS "-w")
endif()

# cmake --build <build> --target mermaid-regenerate, after cmake -DMERMAID_ANTLR_JAR=<antlr4-complete.jar>
set(MERMAID_ANTLR_JAR "" CACHE FILEPATH "ANTLR tool (same version as the runtime) to regenerate the parser")
if(MERMAID_ANTLR_JAR)
    add_custom_target(mermaid-regenerate
            COMMAND ${CMAKE_COMMAND} "-DANTLR_JAR=${MERMAID_ANTLR_JAR}"
                    -P "${CMAKE_CURRENT_SOURCE_DIR}/grammar/regenerate.cmake"
            VERBATIM)
endif()

# -------------------------------------------------------------------------------------------------------------- Qt

if(MERMAID_BUILD_QT)
    if(NOT TARGET Qt6::Core)
        include(${CMAKE_CURRENT_SOURCE_DIR}/cmake/QtHostTools.cmake)
    endif()
    find_package(Qt6 REQUIRED COMPONENTS Core Gui Qml Quick)

    add_library(mermaid-qt STATIC
            include/mermaid/qt/DiagramStyle.h
            include/mermaid/qt/QtTextMeasurer.h
            include/mermaid/qt/SequencePainter.h
            include/mermaid/qt/GraphDiagramPainter.h
            include/mermaid/qt/DiagramItem.h
            src/qt/DiagramStyle.cpp
            src/qt/QtTextMeasurer.cpp
            src/qt/PaintSupport.cpp
            src/qt/SequencePainter.cpp
            src/qt/GraphDiagramPainter.cpp
            src/qt/DiagramItem.cpp)
    add_library(StructuraMermaid::Qt ALIAS mermaid-qt)
    mermaid_target_defaults(mermaid-qt)
    set_target_properties(mermaid-qt PROPERTIES AUTOMOC ON)
    target_compile_features(mermaid-qt PUBLIC cxx_std_20)
    target_link_libraries(mermaid-qt PUBLIC mermaid-core Qt6::Core Qt6::Gui Qt6::Qml Qt6::Quick)
endif()

# ------------------------------------------------------------------------------------------------ example and tests

if(MERMAID_BUILD_EXAMPLES AND MERMAID_BUILD_QT)
    add_executable(mermaid-render examples/mermaid-render.cpp)
    mermaid_target_defaults(mermaid-render)
    target_link_libraries(mermaid-render PRIVATE mermaid-qt)
endif()

if(MERMAID_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
