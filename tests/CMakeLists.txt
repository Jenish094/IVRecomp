add_executable(ivrecomp_tests
    test_endian.cpp
    test_ppc_lifter.cpp
    test_sanity.cpp
    test_xex2.cpp
)
target_link_libraries(ivrecomp_tests PRIVATE
    ivrecomp_common
    ivrecomp_lifter
    Catch2::Catch2WithMain
)
ivrecomp_enable_strict_warnings(ivrecomp_tests)
add_test(NAME ivrecomp_sanity COMMAND ivrecomp_tests)
