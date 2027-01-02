# Where SPARK3D found libraries that vcpkg does not have. Its own folder knows them, and the others have to ask.
foreach(_folder IN ITEMS SPARK3D_DENOISER_DIR SPARK3D_LIBSLVS_DLL_DIR)
    get_directory_property(${_folder} DIRECTORY "${SPARK3D_SOURCE_DIR}" DEFINITION ${_folder})
endforeach()

# Windows looks for libraries beside the program. vcpkg copies its own there, but SolveSpace's library stays
# where it was built, and the denoiser only comes into the folders of SPARK3D. Call this before
# gtest_discover_tests, which starts the program.
function(spark_build_copy_libraries target)
    if(NOT WIN32)
        return()
    endif()
    set(_files "")
    if(SPARK3D_LIBSLVS_DLL)
        list(APPEND _files "${SPARK3D_LIBSLVS_DLL}")
    endif()
    if(SPARK3D_DENOISER_DIR)
        foreach(_name IN ITEMS OpenImageDenoise OpenImageDenoise_core OpenImageDenoise_device_cpu tbb12)
            list(APPEND _files "${SPARK3D_DENOISER_DIR}/${_name}.dll")
        endforeach()
    endif()
    if(_files)
        add_custom_command(TARGET ${target} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different ${_files} "$<TARGET_FILE_DIR:${target}>"
            VERBATIM)
    endif()
endfunction()
