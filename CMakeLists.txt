cmake_minimum_required(VERSION 3.28)

# Year.Month.Build, like all programs of the Spark family: 2027.1.2 is the second build of January 2027.
project(
    SPARK_BUILD
    VERSION 2027.1.1
    DESCRIPTION "Spark Build, a program for buildings (BIM) and architecture, made from the modules of SPARK3D"
    LANGUAGES C CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(SPARK_BUILD_TESTS "Build the tests of Spark Build" ON)
# Its modules have thousands of tests of their own, which run in its repository.
option(SPARK3D_BUILD_TESTS "Build the tests of SPARK3D too" OFF)

if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/external/SPARK3D/CMakeLists.txt")
    message(FATAL_ERROR "The modules of SPARK3D are missing. Run: git submodule update --init --recursive")
endif()

if(SPARK_BUILD_TESTS)
    enable_testing()
endif()

# Everything that Spark Build shares with Spark Designer and Spark Vault: geometry, buildings, view, windows, tablet.
# Without EXCLUDE_FROM_ALL, `ninja` would also build the program SPARK3D.
add_subdirectory(external/SPARK3D EXCLUDE_FROM_ALL)
if(NOT TARGET spark3d::ui_shell)
    message(FATAL_ERROR "SPARK3D was configured without its windows. The summary above says which library is missing.")
endif()

include(cmake/OtherLibraries.cmake)
if(ANDROID)
    # Qt for Android is built without zstd, so it cannot read resources packed with it. SPARK3D sets this for its own folder.
    list(APPEND CMAKE_AUTORCC_OPTIONS --no-zstd)
endif()
add_subdirectory(app)
if(SPARK_BUILD_TESTS)
    add_subdirectory(tests)
endif()
