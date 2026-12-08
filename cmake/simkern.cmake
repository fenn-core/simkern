set(SIMKERN_SUPPORT
        -O3
        -ffp-contract=off
)

set(SIMKERN_CXX_COMMON
        -O3
        -mavx2
        -ffp-contract=off
)

set(SIMKERN_GCC_SCALAR
        ${SIMKERN_CXX_COMMON}
        -fno-tree-vectorize
)

set(SIMKERN_GCC_VECTOR
        ${SIMKERN_CXX_COMMON}
)

set(SIMKERN_CLANG_SCALAR
        ${SIMKERN_CXX_COMMON}
        -fno-vectorize
        -fno-slp-vectorize
)

set(SIMKERN_CLANG_VECTOR
        ${SIMKERN_CXX_COMMON}
)

set(SIMKERN_AVX2
        ${SIMKERN_CXX_COMMON}
        -fno-tree-vectorize
)

set(SIMKERN_AVX_512
        -O3
        -mavx512f
        -ffp-contract=off
        -fno-tree-vectorize
)

set(SIMKERN_FORTRAN
        -O3
        -mavx2
        -ffp-contract=off
)

find_program(SIMKERN_CLANGXX clang++ REQUIRED)


function(simkern_add_problem problem)
    set(root "${PROJECT_SOURCE_DIR}/${problem}")

    add_library(${problem}_core OBJECT
            "${root}/${problem}-core.c"
    )

    target_include_directories(${problem}_core PUBLIC
            "${root}"
    )

    target_compile_options(${problem}_core PRIVATE
            ${SIMKERN_SUPPORT}
    )

    set_property(TARGET ${problem}_core
            PROPERTY SIMKERN_BACKENDS ""
    )

    set_property(TARGET ${problem}_core
            PROPERTY SIMKERN_EXTERNAL_OBJECTS ""
    )
endfunction()


function(simkern_add_cpp_backend problem backend profile)
    set(root "${PROJECT_SOURCE_DIR}/${problem}")
    set(target "${problem}_${backend}")

    add_library(${target} OBJECT
            "${root}/cpp/${problem}.cpp"
    )

    target_include_directories(${target} PRIVATE
            "${root}"
    )

    target_compile_options(${target} PRIVATE
            ${${profile}}
    )

    target_compile_definitions(${target} PRIVATE
            SIMKERN_KERNEL=${target}
    )

    set_property(TARGET ${problem}_core APPEND
            PROPERTY SIMKERN_BACKENDS ${target}
    )
endfunction()


function(simkern_add_clang_backend problem backend profile)
    set(root "${PROJECT_SOURCE_DIR}/${problem}")
    set(source "${root}/cpp/${problem}.cpp")

    set(object_dir
            "${PROJECT_BINARY_DIR}/simkern-objects/${problem}"
    )

    set(object
            "${object_dir}/${problem}_${backend}.o"
    )

    set(depfile
            "${object_dir}/${problem}_${backend}.d"
    )

    add_custom_command(
            OUTPUT "${object}"

            COMMAND ${CMAKE_COMMAND} -E make_directory
            "${object_dir}"

            COMMAND "${SIMKERN_CLANGXX}"
            ${${profile}}
            -std=c++20
            "-I${root}"
            "-DSIMKERN_KERNEL=${problem}_${backend}"
            -MMD
            -MP
            -MF "${depfile}"
            -c "${source}"
            -o "${object}"

            DEPENDS
            "${source}"

            DEPFILE
            "${depfile}"

            VERBATIM
    )

    set_source_files_properties("${object}" PROPERTIES
            GENERATED TRUE
            EXTERNAL_OBJECT TRUE
    )

    set_property(TARGET ${problem}_core APPEND
            PROPERTY SIMKERN_EXTERNAL_OBJECTS "${object}"
    )
endfunction()


function(simkern_add_backend problem backend source profile)
    set(root "${PROJECT_SOURCE_DIR}/${problem}")
    set(target "${problem}_${backend}")

    add_library(${target} OBJECT
            "${root}/${source}"
    )

    target_include_directories(${target} PRIVATE
            "${root}"
    )

    target_compile_options(${target} PRIVATE
            ${${profile}}
    )

    set_property(TARGET ${problem}_core APPEND
            PROPERTY SIMKERN_BACKENDS ${target}
    )
endfunction()


function(simkern_add_benchmark problem source)
    get_property(backends
            TARGET ${problem}_core
            PROPERTY SIMKERN_BACKENDS
    )

    get_property(external_objects
            TARGET ${problem}_core
            PROPERTY SIMKERN_EXTERNAL_OBJECTS
    )

    add_executable(${problem}_bench
            "${PROJECT_SOURCE_DIR}/${source}"
            ${external_objects}
    )

    target_include_directories(${problem}_bench PRIVATE
            "${PROJECT_SOURCE_DIR}/${problem}"
    )

    target_compile_options(${problem}_bench PRIVATE
            ${SIMKERN_SUPPORT}
    )

    target_link_libraries(${problem}_bench PRIVATE
            ${problem}_core
            ${backends}
            benchmark::benchmark
    )

    set_target_properties(${problem}_bench PROPERTIES
            RUNTIME_OUTPUT_DIRECTORY
            "${PROJECT_BINARY_DIR}/bin"
    )
endfunction()