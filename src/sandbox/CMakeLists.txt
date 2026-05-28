add_library(sandbox STATIC
        Sandbox.h
        Sandbox.cpp
        Updator.cpp
        Updator.h
)
target_include_directories(sandbox PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)
target_link_libraries(sandbox
        PUBLIC core
)

add_custom_command(
        TARGET sandbox POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        ${CMAKE_SOURCE_DIR}/src/cs/CsClassLib/bin/Debug/CsClassLib.runtimeconfig.json
        $<TARGET_FILE_DIR:sandbox>
)
add_custom_command(
        TARGET sandbox POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        ${CMAKE_SOURCE_DIR}/src/cs/CsClassLib/bin/Debug/CsClassLib.runtimeconfig.json
        $<TARGET_FILE_DIR:editor>
)
add_custom_command(
        TARGET sandbox POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        ${CMAKE_SOURCE_DIR}/src/cs/CsClassLib/bin/Debug/CsClassLib.dll
        $<TARGET_FILE_DIR:sandbox>
)
add_custom_command(
        TARGET sandbox POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        ${CMAKE_SOURCE_DIR}/src/cs/CsClassLib/bin/Debug/CsClassLib.dll
        $<TARGET_FILE_DIR:editor>
)
add_custom_command(
        TARGET sandbox POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        ${CMAKE_CURRENT_SOURCE_DIR}/assets/image.jpg
        $<TARGET_FILE_DIR:sandbox>
)
add_custom_command(
        TARGET sandbox POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        ${CMAKE_CURRENT_SOURCE_DIR}/assets/image.jpg
        $<TARGET_FILE_DIR:editor>
)
