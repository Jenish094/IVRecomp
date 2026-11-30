add_library(ivrecomp_common INTERFACE)
target_include_directories(ivrecomp_common INTERFACE
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)
target_precompile_headers(ivrecomp_common INTERFACE
    "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/pch.hpp>"
)
target_link_libraries(ivrecomp_common INTERFACE
    fmt::fmt
    spdlog::spdlog
)
ivrecomp_enable_strict_warnings(ivrecomp_common)
