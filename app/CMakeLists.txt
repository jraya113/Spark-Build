find_package(Qt6 COMPONENTS Core Gui Widgets Quick REQUIRED)

# What the About window shows: the version, and the last commit with its date. Changed files without a commit say so.
set(SPARK_BUILD_RELEASE "" CACHE STRING "Name of this release, such as v0.1.0-review.1. Empty for a build of your own.")
string(REGEX REPLACE "^v" "" SPARK_BUILD_SHOWN_VERSION "${SPARK_BUILD_RELEASE}")
if(SPARK_BUILD_SHOWN_VERSION STREQUAL "")
    set(SPARK_BUILD_SHOWN_VERSION "${SPARK_BUILD_VERSION}")
endif()
find_package(Git QUIET)
set(SPARK_BUILD_COMMIT "")
set(SPARK_BUILD_DATE "")
if(GIT_FOUND)
    execute_process(COMMAND "${GIT_EXECUTABLE}" log -1 --format=%h
        WORKING_DIRECTORY "${SPARK_BUILD_SOURCE_DIR}" OUTPUT_VARIABLE SPARK_BUILD_COMMIT OUTPUT_STRIP_TRAILING_WHITESPACE ERROR_QUIET)
    execute_process(COMMAND "${GIT_EXECUTABLE}" log -1 --format=%cs
        WORKING_DIRECTORY "${SPARK_BUILD_SOURCE_DIR}" OUTPUT_VARIABLE SPARK_BUILD_DATE OUTPUT_STRIP_TRAILING_WHITESPACE ERROR_QUIET)
endif()
if(SPARK_BUILD_DATE STREQUAL "")
    string(TIMESTAMP SPARK_BUILD_DATE "%Y-%m-%d" UTC)
endif()
configure_file(src/build_facts.hpp.in "${CMAKE_CURRENT_BINARY_DIR}/build_facts.hpp" @ONLY)

# What makes the shared windows those of Spark Build. A library, so that the tests can use it.
add_library(spark_build_identity STATIC
    include/spark_build/identity.hpp
    include/spark_build/wording.hpp
    src/identity.cpp
    src/wording.cpp
    spark_build.qrc
)
set_target_properties(spark_build_identity PROPERTIES AUTORCC ON)
target_include_directories(spark_build_identity PUBLIC include PRIVATE "${CMAKE_CURRENT_BINARY_DIR}")
target_link_libraries(spark_build_identity
    PUBLIC spark3d_compile_options spark3d::ui_shell spark3d::ui_help spark3d::ui_icons Qt6::Core Qt6::Gui Qt6::Widgets
)
target_compile_features(spark_build_identity PUBLIC cxx_std_20)

qt_add_executable(spark_build_app
    src/main.cpp
    src/self_test.cpp
    src/self_test.hpp
)
set_target_properties(spark_build_app PROPERTIES
    OUTPUT_NAME "SparkBuild"
    WIN32_EXECUTABLE ON # Otherwise Windows opens a black text window beside the program.
)
target_link_libraries(spark_build_app PRIVATE spark_build_identity spark3d::drawing spark3d::kernel Qt6::Quick)

if(WIN32)
    set(PROJECT_VERSION "${SPARK_BUILD_VERSION}")
    set(SPARK3D_ICON "${SPARK_BUILD_SOURCE_DIR}/packaging/icon.ico")
    set(SPARK3D_PROGRAM_NAME "Spark Build")
    set(SPARK3D_PROGRAM_FILE "SparkBuild.exe")
    configure_file("${SPARK3D_SOURCE_DIR}/packaging/windows/program.rc.in" "${CMAKE_CURRENT_BINARY_DIR}/SparkBuild.rc" @ONLY)
    target_sources(spark_build_app PRIVATE "${CMAKE_CURRENT_BINARY_DIR}/SparkBuild.rc")
    set_source_files_properties("${CMAKE_CURRENT_BINARY_DIR}/SparkBuild.rc" PROPERTIES OBJECT_DEPENDS "${SPARK3D_ICON}")
endif()

if(ANDROID)
    target_link_libraries(spark_build_app PRIVATE spark3d::ui_android)
    # The Java code and the pictures of SPARK3D's app, with the manifest and the icon of this one over them
    set(_package "${CMAKE_CURRENT_BINARY_DIR}/android-package")
    file(REMOVE_RECURSE "${_package}")
    file(COPY "${SPARK3D_SOURCE_DIR}/android/src" "${SPARK3D_SOURCE_DIR}/android/res" DESTINATION "${_package}")
    file(COPY "${SPARK_BUILD_SOURCE_DIR}/android/" DESTINATION "${_package}")
    include("${SPARK3D_SOURCE_DIR}/cmake/AndroidApp.cmake")
    spark3d_android_app(spark_build_app "${_package}")
else()
    # The windows look for the programs that they start (CalculiX, DWG, spark3d-bim, vault server) beside this one.
    set_target_properties(spark_build_app PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${SPARK3D_BINARY_DIR}/ui/shell")
    foreach(_helper IN ITEMS spark3d_dwg_program spark3d_bim_program spark3d_pdm_server spark3d_circuit_program spark3d_aerodynamics_program spark3d_claude_extension)
        if(TARGET ${_helper})
            add_dependencies(spark_build_app ${_helper})
        endif()
    endforeach()
    spark_build_copy_libraries(spark_build_app)
    include("${SPARK_BUILD_SOURCE_DIR}/cmake/Install.cmake")
endif()
