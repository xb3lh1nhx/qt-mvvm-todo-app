if (WIN32)
    get_target_property(QMAKE_EXECUTABLE Qt${QT_VERSION_MAJOR}::qmake IMPORTED_LOCATION)
    get_filename_component(QT_BIN_DIR "${QMAKE_EXECUTABLE}" DIRECTORY)
    
	find_program(WINDEPLOYQT_EXECUTABLE windeployqt HINTS "${QT_BIN_DIR}")
	message(STATUS "WINDEPLOYQT_EXECUTABLE: " ${WINDEPLOYQT_EXECUTABLE})
endif()

# automatically copy Qt dependencies to target output dir after build
function(windeployqt target_name)
    if (WIN32)
        add_custom_command(TARGET ${target_name} POST_BUILD
            COMMAND "${CMAKE_COMMAND}" -E
            env PATH="${_qt_bin_dir}" "${WINDEPLOYQT_EXECUTABLE}"
            --verbose 0
            --no-compiler-runtime
            --dir \"${CMAKE_RUNTIME_OUTPUT_DIRECTORY}\"
            \"$<TARGET_FILE:${target_name}>\"
            COMMENT "Deploying Qt..."
        )
    endif()
endfunction()
