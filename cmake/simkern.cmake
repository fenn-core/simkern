function(simkern_add_problem problem)
    set(root "${PROJECT_SOURCE_DIR}/${problem}")

    add_library(${problem}_core OBJECT
        "${root}/${problem}-core.c"
    )

    target_include_directories(${problem}_core PUBLIC
        "${root}"
    )

    target_compile_options(${problem}_core PRIVATE
        -Wall -Wextra -Wpedantic -Werror=return-type
    )
endfunction()


function(simkern_add_backend problem backend source)
    set(root "${PROJECT_SOURCE_DIR}/${problem}")
    set(target "${problem}_${backend}")

    add_library(${target} OBJECT
        "${root}/${source}"
    )

    target_include_directories(${target} PRIVATE
        "${root}"
    )

    target_compile_options(${target} PRIVATE
        ${ARGN}
    )
endfunction()
