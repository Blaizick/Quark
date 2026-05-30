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