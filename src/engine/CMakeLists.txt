# Library - Engine
add_library(medusa_engine STATIC
    "core/config_yaml.cpp"
    "core/platform.cpp"
    "core/window.cpp"

    "engine.cpp"
    "events.cpp"

    "input/mouse.cpp"
    "input/keyboard.cpp"

    "geometry/geometry.cpp"
    "geometry/geometry_buffer.cpp"
    "geometry/cube.cpp"
    "geometry/torus.cpp"
    "geometry/icosphere.cpp"
    "geometry/cylinder.cpp"
    "geometry/teapot.cpp"

    "geometry/model.cpp"

    "graphics/font.cpp"

    "renderer/renderer.cpp"
    "renderer/render_group.cpp"
    "renderer/render_pass.cpp"

    "renderer/renderers/mesh_renderer.cpp"
    "renderer/renderers/text_buffer.cpp"
    "renderer/renderers/text_renderer.cpp"

    "game/scene_graph.cpp"
    "game/view.cpp"
    "game/multi_view.cpp"
    "game/scene.cpp"

    "game/components/transform_component.cpp"
    "game/components/object_component.cpp"
    "game/components/mesh_component.cpp"
    "game/objects/entity.cpp"

    "resources/geometry_factory.cpp"
    "resources/model_loader.cpp"
    "resources/texture_loader.cpp"
    "resources/shader_loader.cpp"
    "resources/pipeline_state_parser.cpp"
    "resources/asset_directory.cpp"
    "resources/asset_manager.cpp"
    "resources/asset_cache.cpp"

    "resources/fonts/font_loader.cpp"
    "resources/fonts/font_atlas.cpp"
    "resources/fonts/glyph_generator.cpp"
    "resources/fonts/bitmap_generator.cpp"
    "resources/fonts/msdf_generator.cpp"

    "utilities/logging.cpp"
    "utilities/timing.cpp"
)


target_link_libraries(medusa_engine PUBLIC yaml-cpp::yaml-cpp)
target_link_libraries(medusa_engine PUBLIC glm::glm-header-only)
target_link_libraries(medusa_engine PRIVATE spdlog::spdlog)
target_link_libraries(medusa_engine PUBLIC Boost::boost)
target_link_libraries(medusa_engine PRIVATE Boost::filesystem)
target_link_libraries(medusa_engine PRIVATE assimp::assimp)
target_link_libraries(medusa_engine PRIVATE msdfgen::msdfgen msdfgen::msdfgen-ext)
target_link_libraries(medusa_engine PRIVATE harfbuzz::harfbuzz harfbuzz::harfbuzz-subset)

target_link_libraries(medusa_engine
    PUBLIC
    $<TARGET_NAME_IF_EXISTS:SDL2::SDL2main>
    $<IF:$<TARGET_EXISTS:SDL2::SDL2>,SDL2::SDL2,SDL2::SDL2-static>
)

target_link_libraries(medusa_engine
    PRIVATE
    $<IF:$<TARGET_EXISTS:SDL2_image::SDL2_image>,SDL2_image::SDL2_image,SDL2_image::SDL2_image-static>
    $<IF:$<TARGET_EXISTS:SDL2_ttf::SDL2_ttf>,SDL2_ttf::SDL2_ttf,SDL2_ttf::SDL2_ttf-static>
)

# Backends link themselves into the engine from their own CMakeLists.txt.
