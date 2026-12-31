set(PRECOMPILED_EXTENSIONS
        Lodestone.Minecraft.Java
)

foreach(ext IN LISTS PRECOMPILED_EXTENSIONS)
    add_dependencies(Lodestone.CLI ${ext})

    add_custom_command(TARGET Lodestone.CLI POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E make_directory
            "$<TARGET_FILE_DIR:Lodestone.CLI>/extensions"

            COMMAND ${CMAKE_COMMAND} -E copy
            "$<TARGET_FILE:${ext}>"
            "$<TARGET_FILE_DIR:Lodestone.CLI>/extensions/$<TARGET_FILE_NAME:${ext}>"

            COMMENT "Copying ${ext} to CLI extensions"
            VERBATIM
    )
endforeach()