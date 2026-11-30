add_executable(ivrecomp_tests test_sanity.cpp)
target_link_libraries(ivrecomp_tests PRIVATE
    ivrecomp_common
    Catch2::Catch2WithMain
)
ivrecomp_enable_strict_warnings(ivrecomp_tests)
add_test(NAME ivrecomp_sanity COMMAND ivrecomp_tests)
