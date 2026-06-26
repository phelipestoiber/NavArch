add_executable(unit_tests unit/test_parametric.cpp)

target_link_libraries(unit_tests PRIVATE 
    naval_core 
    naval_geometry 
    GTest::gtest 
    GTest::gtest_main
)

add_test(NAME unit_tests COMMAND unit_tests)
