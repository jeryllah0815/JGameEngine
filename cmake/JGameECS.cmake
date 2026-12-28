function(jge_configure_standalone_ecs_target target_name)
    set(ecs_source_directory
        "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/../core/src"
    )

    target_sources(${target_name} PRIVATE
        "${ecs_source_directory}/ECS/ComponentType.cpp"
    )

    target_include_directories(${target_name} PRIVATE
        "${ecs_source_directory}"
    )

    target_compile_features(${target_name} PRIVATE
        cxx_std_23
    )

    target_compile_definitions(${target_name} PRIVATE
        JGE_ECS_STANDALONE
    )
endfunction()
