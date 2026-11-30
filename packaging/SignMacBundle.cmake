# Ad-hoc signs the StructuraSystems.app bundle in the install tree (macOS only). Run as the last install step.
# Input: STRUCTURA_APP_DIR (path of the .app).
#
# --deep does not sign Mach-O files below Contents/Resources (the QML plugins), and install_name_tool invalidates
# signatures (arm64 refuses to load unsigned / invalidly signed code), so every Mach-O file is signed on its own,
# innermost first, then the bundle itself, and the result is verified.

if(NOT IS_DIRECTORY "${STRUCTURA_APP_DIR}")
    message(FATAL_ERROR "StructuraSystems signing: ${STRUCTURA_APP_DIR} not found")
endif()

set(_files "")
foreach(_tree IN ITEMS "Contents/Frameworks" "Contents/PlugIns" "Contents/Resources/qml")
    foreach(_glob IN ITEMS "*.dylib" "*.so")
        file(GLOB_RECURSE _found "${STRUCTURA_APP_DIR}/${_tree}/${_glob}")
        list(APPEND _files ${_found})
    endforeach()
endforeach()
list(REMOVE_DUPLICATES _files)

foreach(_file IN LISTS _files)
    if(IS_SYMLINK "${_file}")
        continue()
    endif()
    execute_process(COMMAND codesign --force --sign - "${_file}" RESULT_VARIABLE _result ERROR_VARIABLE _error)
    if(NOT _result EQUAL 0)
        message(FATAL_ERROR "codesign of ${_file} failed (${_result}): ${_error}")
    endif()
endforeach()

# The bundle without --deep: the nested code is signed already.
execute_process(COMMAND codesign --force --sign - "${STRUCTURA_APP_DIR}" RESULT_VARIABLE _result ERROR_VARIABLE _error)
if(NOT _result EQUAL 0)
    message(FATAL_ERROR "codesign of ${STRUCTURA_APP_DIR} failed (${_result}): ${_error}")
endif()
execute_process(COMMAND codesign --verify "${STRUCTURA_APP_DIR}" RESULT_VARIABLE _result ERROR_VARIABLE _error)
if(NOT _result EQUAL 0)
    message(FATAL_ERROR "codesign verification of ${STRUCTURA_APP_DIR} failed (${_result}): ${_error}")
endif()
# --strict is known to complain about Mach-O files below Contents/Resources (the QML plugins): only a warning.
execute_process(COMMAND codesign --verify --strict --verbose=2 "${STRUCTURA_APP_DIR}"
    RESULT_VARIABLE _result OUTPUT_VARIABLE _output ERROR_VARIABLE _error)
if(NOT _result EQUAL 0)
    message(WARNING "codesign --verify --strict of ${STRUCTURA_APP_DIR} reported problems (${_result}):
${_output}${_error}")
endif()
list(LENGTH _files _count)
message(STATUS "Signed ${_count} Mach-O files and the bundle ${STRUCTURA_APP_DIR}")
