# With Conan the tools (moc, rcc, ...) of the target Qt may not start, because their libraries are not on the library
# path. The host Qt (QT_HOST_PATH, set by the Conan build environment) ships working tools, so the Qt6:: tool targets
# are defined to point there before the Qt6 config defines them. Same approach as in the StructuraSystems build.
# Pass -DSTRUCTURA_QT_HOST_PATH=<Qt folder> if the Conan build environment is not active.
if(DEFINED ENV{QT_HOST_PATH})
    set(STRUCTURA_QT_HOST_PATH "$ENV{QT_HOST_PATH}" CACHE PATH "Qt installation whose tools are used for the build" FORCE)
endif()
if(STRUCTURA_QT_HOST_PATH)
    file(GLOB QT_HOST_TOOLS "${STRUCTURA_QT_HOST_PATH}/bin/*" "${STRUCTURA_QT_HOST_PATH}/libexec/*")
    foreach(tool_path IN LISTS QT_HOST_TOOLS)
        get_filename_component(tool_name "${tool_path}" NAME)
        if(CMAKE_HOST_WIN32)
            if(NOT tool_name MATCHES "\\.exe$")
                continue()
            endif()
            string(REGEX REPLACE "\\.exe$" "" tool_name "${tool_name}")
        endif()
        if(NOT IS_DIRECTORY "${tool_path}" AND NOT tool_name MATCHES "\\." AND NOT TARGET Qt6::${tool_name})
            add_executable(Qt6::${tool_name} IMPORTED GLOBAL)
            set_target_properties(Qt6::${tool_name} PROPERTIES IMPORTED_LOCATION "${tool_path}")
        endif()
    endforeach()
endif()
