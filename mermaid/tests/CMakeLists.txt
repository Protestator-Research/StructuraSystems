# Every test program is its own CTest entry, so `ctest -j` runs them in parallel.
function(mermaid_test name)
    add_executable(${name} ${name}.cpp)
    mermaid_target_defaults(${name})
    target_link_libraries(${name} PRIVATE ${ARGN})
    add_test(NAME ${name} COMMAND ${name})
    set_tests_properties(${name} PROPERTIES TIMEOUT 120)
endfunction()

mermaid_test(test_syntax mermaid-core)
mermaid_test(test_problems mermaid-core)
mermaid_test(test_preprocessing mermaid-core)
# The robustness cases use large inputs: one CTest entry per case, so that they run in parallel. The entries are read
# from the source, so a new case cannot be forgotten.
add_executable(test_robustness test_robustness.cpp)
mermaid_target_defaults(test_robustness)
target_link_libraries(test_robustness PRIVATE mermaid-core)
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS test_robustness.cpp)
file(STRINGS test_robustness.cpp robustness_cases REGEX "^TEST\\([A-Za-z0-9_]+\\)")
foreach(line IN LISTS robustness_cases)
    string(REGEX REPLACE "^TEST\\(([A-Za-z0-9_]+)\\).*" "\\1" case "${line}")
    add_test(NAME robustness_${case} COMMAND test_robustness ${case})
    set_tests_properties(robustness_${case} PROPERTIES TIMEOUT 120)
endforeach()
mermaid_test(test_layout mermaid-core)

if(MERMAID_BUILD_QT)
    mermaid_test(test_painting mermaid-qt)
    mermaid_test(test_item mermaid-qt)
    target_compile_definitions(test_painting PRIVATE MERMAID_TEST_DATA="${CMAKE_CURRENT_SOURCE_DIR}/data")
    set_tests_properties(test_painting test_item PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")

    if(TARGET mermaid-render)
        foreach(sample simple full arrows activations)
            add_test(NAME render_${sample}
                    COMMAND mermaid-render ${CMAKE_CURRENT_SOURCE_DIR}/data/${sample}.mmd
                            ${CMAKE_CURRENT_BINARY_DIR}/${sample}.png)
            set_tests_properties(render_${sample} PROPERTIES TIMEOUT 60 ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
        endforeach()
    endif()
endif()
