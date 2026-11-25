# Library - OpenGL
add_library(medusa_opengl STATIC
    "gl.cpp"
    "context_gl.cpp"

    "graphics/vertex_input_gl.cpp"

    "graphics/shader_gl.cpp"
    "graphics/memory_gl.cpp"
    "graphics/texture_gl.cpp"
    "graphics/texture_handles_gl.cpp"

    "graphics/pipeline_state_stack_gl.cpp"
    "graphics/graphics_pipeline_gl.cpp"
    "graphics/resource_set_gl.cpp"
    "graphics/command_list_gl.cpp"
)


target_link_libraries(medusa_opengl PRIVATE OpenGL::GL)
target_link_libraries(medusa_opengl PRIVATE GLEW::GLEW)
target_link_libraries(medusa_opengl PRIVATE spdlog::spdlog)

target_link_libraries(medusa_opengl
    PUBLIC
    $<TARGET_NAME_IF_EXISTS:SDL2::SDL2main>
    $<IF:$<TARGET_EXISTS:SDL2::SDL2>,SDL2::SDL2,SDL2::SDL2-static>
)


# The engine creates the context (engine/core/platform.cpp), so it links the backend.
target_link_libraries(medusa_engine PRIVATE medusa_opengl)
