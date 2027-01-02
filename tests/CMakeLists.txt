find_package(GTest CONFIG REQUIRED)
find_package(Qt6 COMPONENTS Quick Test REQUIRED)
include(GoogleTest)

add_executable(spark_build_tests
    identity_tests.cpp
    test_main.cpp
    windows_tests.cpp
    wording_tests.cpp
)
target_link_libraries(spark_build_tests PRIVATE spark_build_identity spark3d::ui_desktop spark3d::ui_tablet Qt6::Quick Qt6::Test GTest::gtest)
spark_build_copy_libraries(spark_build_tests)
gtest_discover_tests(spark_build_tests DISCOVERY_TIMEOUT 60 PROPERTIES TIMEOUT 300)

find_package(Python3 COMPONENTS Interpreter QUIET)
if(Python3_FOUND)
    add_test(NAME Packaging COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/packaging_tests.py")
endif()
