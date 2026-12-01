add_library(ivrecomp_lifter STATIC
    src/ppc_lifter.cpp
    src/xex2.cpp
)
target_include_directories(ivrecomp_lifter PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)
target_link_libraries(ivrecomp_lifter PUBLIC ivrecomp_common)
ivrecomp_enable_strict_warnings(ivrecomp_lifter)

file(GLOB lifted_sources CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/generated/*.cpp"
)
if(lifted_sources)
    add_library(ivrecomp_lifted OBJECT ${lifted_sources})
    target_link_libraries(ivrecomp_lifted PRIVATE ivrecomp_common)
    target_precompile_headers(ivrecomp_lifted PRIVATE
        "$<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/common/pch.hpp>"
    )
    ivrecomp_enable_strict_warnings(ivrecomp_lifted)
    if(MSVC)
        target_compile_options(ivrecomp_lifted PRIVATE /w)
    elseif(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
        target_compile_options(ivrecomp_lifted PRIVATE -w)
    endif()
endif()
