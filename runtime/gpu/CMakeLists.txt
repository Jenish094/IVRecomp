add_library(ivrecomp_runtime_gpu INTERFACE)
target_link_libraries(ivrecomp_runtime_gpu INTERFACE
    ivrecomp_common
    SDL3::SDL3
)
ivrecomp_enable_strict_warnings(ivrecomp_runtime_gpu)
