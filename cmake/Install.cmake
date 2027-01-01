# Installs a self-contained copy of Spark Build: `cmake --install <build folder> --prefix <folder> --component SparkBuild`.
#
#   Linux:   bin/SparkBuild, lib/*.so*, and Qt's plugins and QML
#   Windows: SparkBuild.exe and its DLLs side by side, plus Qt's plugins and QML
#
# The programs beside it are those that the Building tab and its neighbors start. Microsoft's Visual C++ runtime is left
# out, because the GPL may not allow shipping it with the program. The installer offers to get it from Microsoft.

set(_part COMPONENT SparkBuild)
set(SPARK3D_QT_PREFIX "${QT6_INSTALL_PREFIX}")
set(SPARK3D_QT_PLUGINS "${QT6_INSTALL_PLUGINS}")
set(SPARK3D_QT_QML "${QT6_INSTALL_QML}")
if(WIN32)
    set(_programs_folder ".")
    set(SPARK3D_LIB_DIR ".")
    set(_qt_conf_prefix ".")
    set(_system "win-x64")
else()
    set(_programs_folder "bin")
    set(SPARK3D_LIB_DIR "lib")
    set(_qt_conf_prefix "..")
    set(_system "linux-x64")
endif()
set(_tools "${SPARK3D_SOURCE_DIR}/toolchains")

# A tool that tools-manifest.json of SPARK3D names and its script fetches. A release needs all of them.
function(_spark_build_missing tool)
    if(SPARK3D_REQUIRE_DEPS)
        message(FATAL_ERROR "SPARK3D_REQUIRE_DEPS is ON, but ${tool} is missing. Run external/SPARK3D/scripts/setup_tools.")
    endif()
    message(STATUS "Spark Build: installed without ${tool}")
endfunction()

# What the program starts: DWG files, buildings on the command line, a vault on this computer, and circuits
set(SPARK3D_INSTALL_PROGRAMS "")
foreach(_program IN ITEMS spark_build_app spark3d_dwg_program spark3d_bim_program spark3d_pdm_server spark3d_circuit_program spark3d_aerodynamics_program)
    if(TARGET ${_program})
        if(NOT WIN32)
            set_target_properties(${_program} PROPERTIES INSTALL_RPATH "$ORIGIN/../lib")
        endif()
        install(TARGETS ${_program} RUNTIME DESTINATION "${_programs_folder}" ${_part})
        string(APPEND SPARK3D_INSTALL_PROGRAMS " \"$<TARGET_FILE:${_program}>\"")
    endif()
endforeach()

# The chips of circuits: simavr, and what simulates a Raspberry Pi Pico, a Raspberry Pi and an ESP32
if(TARGET spark3d_circuit_program)
    foreach(_what IN ITEMS AVR_LIBRARY PICO_FOLDER PI_FOLDER ESP32_FOLDER ESP32SIM_LICENSE)
        get_property(_${_what} GLOBAL PROPERTY SPARK3D_${_what})
    endforeach()
    if(_AVR_LIBRARY)
        install(PROGRAMS "${_AVR_LIBRARY}" DESTINATION "${_programs_folder}" ${_part})
        install(FILES "${SPARK3D_SOURCE_DIR}/external/simavr/COPYING" DESTINATION "licenses" RENAME "simavr.txt" ${_part})
    endif()
    if(_PICO_FOLDER)
        install(DIRECTORY "${_PICO_FOLDER}" DESTINATION "${_programs_folder}" ${_part})
        install(FILES "${_PICO_FOLDER}/rp2040js/LICENSE" DESTINATION "licenses" RENAME "rp2040js.txt" ${_part})
    endif()
    if(_PI_FOLDER)
        install(DIRECTORY "${_PI_FOLDER}" DESTINATION "${_programs_folder}" ${_part} FILES_MATCHING PATTERN "*.py")
    endif()
    if(_ESP32_FOLDER)
        install(DIRECTORY "${_ESP32_FOLDER}" DESTINATION "${_programs_folder}" ${_part})
        install(FILES "${_ESP32SIM_LICENSE}" DESTINATION "licenses" RENAME "esp32sim.txt" ${_part})
        install(FILES "${SPARK3D_SOURCE_DIR}/core/electronics/esp32/esp-rom-elfs-license.txt" DESTINATION "licenses" RENAME "esp-rom-elfs.txt" ${_part})
    endif()
endif()

# The extension that connects the Claude desktop app
get_property(_claude_extension GLOBAL PROPERTY SPARK3D_CLAUDE_EXTENSION)
if(_claude_extension)
    install(FILES "${_claude_extension}" DESTINATION "${_programs_folder}" ${_part})
endif()

# CalculiX, for stress in buildings and parts
set(_calculix "${_tools}/calculix/2.24.0-spark3d.1/CalculiX-2.24.0-spark3d.1-${_system}")
if(EXISTS "${_calculix}/bin/ccx${CMAKE_EXECUTABLE_SUFFIX}")
    install(PROGRAMS "${_calculix}/bin/ccx${CMAKE_EXECUTABLE_SUFFIX}" DESTINATION "${_programs_folder}/toolchains/calculix" ${_part})
    install(DIRECTORY "${_calculix}/doc/licenses/" DESTINATION "licenses/calculix" ${_part})
    install(FILES "${_calculix}/doc/THIRD_PARTY_NOTICES.md" DESTINATION "licenses/calculix" ${_part})
else()
    _spark_build_missing("CalculiX")
endif()

# The model for voice control
if(EXISTS "${_tools}/speech/ggml-small.en-q5_1.bin")
    install(FILES "${_tools}/speech/ggml-small.en-q5_1.bin" DESTINATION "${_programs_folder}/speech" ${_part})
else()
    _spark_build_missing("the speech model")
endif()

# cadmpeg, which reads parts of SolidWorks and Inventor
set(_cadmpeg "${_tools}/cadmpeg/0.7.15")
if(NOT WIN32)
    string(APPEND _cadmpeg "/cadmpeg-x86_64-unknown-linux-gnu")
endif()
if(EXISTS "${_cadmpeg}/cadmpeg${CMAKE_EXECUTABLE_SUFFIX}")
    install(PROGRAMS "${_cadmpeg}/cadmpeg${CMAKE_EXECUTABLE_SUFFIX}" DESTINATION "${_programs_folder}" ${_part})
    install(FILES "${_cadmpeg}/LICENSE" DESTINATION "licenses" RENAME "cadmpeg.txt" ${_part})
    install(FILES "${SPARK3D_SOURCE_DIR}/packaging/cadmpeg/THIRD_PARTY_LICENSES.txt" DESTINATION "licenses" RENAME "cadmpeg-parts.txt" ${_part})
else()
    _spark_build_missing("cadmpeg")
endif()

# The program that writes crash reports
find_program(SPARK3D_CRASH_HANDLER NAMES crashpad_handler
    HINTS "${VCPKG_INSTALLED_DIR}/${VCPKG_TARGET_TRIPLET}/tools/sentry-native" NO_DEFAULT_PATH)
if(SPARK3D_CRASH_HANDLER)
    install(PROGRAMS "${SPARK3D_CRASH_HANDLER}" DESTINATION "${_programs_folder}" ${_part})
    add_custom_command(TARGET spark_build_app POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different "${SPARK3D_CRASH_HANDLER}" "$<TARGET_FILE_DIR:spark_build_app>" VERBATIM)
endif()

# Open Image Denoise loads the part for the processor by itself, so nothing else names that file.
set(SPARK3D_DENOISER_PART "")
if(TARGET OpenImageDenoise)
    file(GLOB SPARK3D_DENOISER_PART
        "${SPARK3D_DENOISER_DIR}/OpenImageDenoise_device_cpu.dll" "${SPARK3D_DENOISER_DIR}/libOpenImageDenoise_device_cpu.so.*")
    if(NOT SPARK3D_DENOISER_PART)
        message(FATAL_ERROR "Open Image Denoise has no part for the processor in ${SPARK3D_DENOISER_DIR}")
    endif()
    install(FILES ${SPARK3D_DENOISER_PART} DESTINATION "${SPARK3D_LIB_DIR}" ${_part})
    get_filename_component(_doc "${SPARK3D_DENOISER_DIR}/../doc" ABSOLUTE)
    install(FILES "${_doc}/LICENSE.txt" DESTINATION "licenses" RENAME "oidn.txt" ${_part})
    install(FILES "${_doc}/third-party-programs.txt" DESTINATION "licenses" RENAME "oidn-parts.txt" ${_part})
    install(FILES "${_doc}/third-party-programs-oneTBB.txt" DESTINATION "licenses" RENAME "oidn-onetbb.txt" ${_part})
endif()

install(FILES "${SPARK_BUILD_SOURCE_DIR}/LICENSE" "${SPARK3D_SOURCE_DIR}/THIRD_PARTY_NOTICES.md" DESTINATION "." ${_part})
install(DIRECTORY "${SPARK3D_SOURCE_DIR}/addon-kit" DESTINATION "." ${_part} PATTERN "__pycache__" EXCLUDE)
install(FILES "${SPARK3D_SOURCE_DIR}/external/libslvs/COPYING.txt" DESTINATION "licenses" RENAME "libslvs.txt" ${_part})

# In a folder of its own, because Qt would also use it for the programs in the build folder.
file(CONFIGURE OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/install/qt.conf" CONTENT
"[Paths]
Prefix = @_qt_conf_prefix@
Plugins = @SPARK3D_QT_PLUGINS@
QmlImports = @SPARK3D_QT_QML@
" @ONLY)
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/install/qt.conf" DESTINATION "${_programs_folder}" ${_part})

set(SPARK3D_INSTALL_FOLDER "$<TARGET_FILE_DIR:spark_build_app>")
set(SPARK3D_INSTALL_PLUGINS "platforms platforminputcontexts platformthemes xcbglintegrations egldeviceintegrations imageformats iconengines styles tls networkinformation multimedia printsupport")
set(SPARK3D_INSTALL_QML ON)
configure_file("${SPARK3D_SOURCE_DIR}/cmake/InstallRuntime.cmake.in" "${CMAKE_CURRENT_BINARY_DIR}/InstallRuntime.cmake.in" @ONLY)
file(GENERATE OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/InstallRuntime-$<CONFIG>.cmake" INPUT "${CMAKE_CURRENT_BINARY_DIR}/InstallRuntime.cmake.in")
install(SCRIPT "${CMAKE_CURRENT_BINARY_DIR}/InstallRuntime-$<CONFIG>.cmake" ${_part})
