add_executable(watermark_tests
    watermark_test.cpp
)

target_link_libraries(watermark_tests PRIVATE
    watermark_lib
    GTest::gtest_main 
)

include(GoogleTest)
gtest_discover_tests(watermark_tests)