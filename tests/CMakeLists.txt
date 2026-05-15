cmake_minimum_required(VERSION 3.10)

find_package(GTest REQUIRED)

set(TEST_SOURCES
    test_main.cpp
    test_snp_core.cpp
)

add_executable(snp_core_test ${TEST_SOURCES})

target_link_libraries(snp_core_test
    PRIVATE
    snp_core
    GTest::gtest
    GTest::gtest_main
)

target_include_directories(snp_core_test
    PRIVATE
    ${CMAKE_SOURCE_DIR}/include
)

set_target_properties(snp_core_test PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)

add_custom_command(TARGET snp_core_test POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:snp_core>
        $<TARGET_FILE_DIR:snp_core_test>
)

include(GoogleTest)
gtest_discover_tests(snp_core_test)
