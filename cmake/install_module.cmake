# install_module(TARGET <target> NAMESPACE <ns>)
# Provides a reusable install + CMake config export for each module.
function(install_module)
    cmake_parse_arguments(ARG "" "TARGET;NAMESPACE" "" ${ARGN})

    install(TARGETS ${ARG_TARGET}
        EXPORT  ${ARG_TARGET}Targets
        LIBRARY DESTINATION lib
        ARCHIVE DESTINATION lib
        RUNTIME DESTINATION bin
        INCLUDES DESTINATION include
    )

    install(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/include/
        DESTINATION include
    )

    install(EXPORT ${ARG_TARGET}Targets
        FILE      ${ARG_TARGET}Config.cmake
        NAMESPACE ${ARG_NAMESPACE}::
        DESTINATION lib/cmake/${ARG_TARGET}
    )
endfunction()
