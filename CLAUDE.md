# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Build System

This is a C++20 CMake project using vcpkg for dependency management. It targets Windows with MSVC.

```bash
# Configure (CMakePresets.json: Ninja + MSVC, build dir bin/, toolchain from $env{VCPKG_ROOT}; run inside a vcvars64 shell)
cmake --preset x64-debug      # or x64-release

# Build
cmake --build bin

# Run (from any working directory)
./bin/medusa.exe
```

Paths resolve from the executable's directory (`SDL_GetBasePath`, through `Platform::basePath()`), not the working directory: `../config/`, the registered `../data/`, and `medusa.log` (written next to the exe). So the exe must sit one level below the repo root, as `bin/` does; the root `CMakeLists.txt` sets `CMAKE_RUNTIME_OUTPUT_DIRECTORY` so every sample lands directly in `bin/`.

The root `CMakeLists.txt` is the entry point: platform/backend selection, every `find_package` (so imported targets are visible to all subdirectories), global include dirs and compile definitions, then `add_subdirectory` for `src/engine`, each enabled backend (`src/opengl`) and each sample (`samples/<name>`). Each of those has its own `CMakeLists.txt` with its sources and links. A backend links itself into `medusa_engine` from its own file.

There are no automated tests or lint steps yet.

## Project Structure

Two static libraries compose the engine:

- **`medusa_engine`** — Platform-agnostic engine: platform/window, YAML config loading (`engine/core/`), spdlog logging and timing (`engine/utilities/`), geometry, rendering pipeline, asset management, game objects, font system
- **`medusa_opengl`** — OpenGL 4.6 implementation of all graphics interfaces

Sample apps live under `samples/`, one directory each. `samples/gl_demo/` builds the `medusa` executable (`main.cpp`), which runs the `GLDemo` test harness.

Public headers live under `include/medusa/`; implementation under `src/`. Both `include/` and `src/` are on the include path, so internal headers use `#include "..."` paths relative to `src/`.

## Architecture

### Graphics Abstraction

All graphics concepts are defined as pure interfaces in `include/medusa/graphics/`. The OpenGL implementations live in `src/opengl/graphics/`. Adding a new backend means implementing these interfaces and a new `IContext`.

Key interfaces:
- `IContext` (`src/opengl/context_gl.h`) — device; creates shaders, textures, GPU memory, vertex inputs
- `IShader` / `ShaderGL` — GLSL program
- `ITexture` / `TextureGL` — 2D textures with filtering, wrapping, swizzle. Created by `IContext::createTexture(ptr, width, height, format, usage = Sampled)`; only `Sampled` textures get a slot. `index()` is the texture's slot in the backend texture table (GL: `TextureHandlesGL`, an SSBO of bindless handles at binding 0, read by shaders as `Textures`)
- `IMemory` / `MemoryGL` — typed GPU buffer (Uniform, ShaderStorage, Array, ElementArray, etc.)
- `IVertexInput` / `VertexInputGL` — VAO; vertex buffers per slot (with format and divisor) plus the index buffer

Forward declarations for all graphics types are in `include/medusa/graphics_fwd.h`.

### GPU Feature Compatibility

Any GPU feature set proposal needs a compatibility check for OpenGL/Metal/Vulkan/ES 3.2, with appropriate alternative and/or fallbacks.

### Rendering Pipeline

Rendering is organized as a hierarchy: `IScene → IView → IRenderPass → IRenderer`.

- **IRenderer** (`Renderer`, `MeshRenderer`, `TextRenderer`) — `prepare(TargetFormat)` builds its `IGraphicsPipeline` (shader + vertex input + `PipelineState` + topology + target formats) through `IContext::createGraphicsPipeline`; records `bindPipeline` and draws
- **IRenderPass** (`RenderPass(context, target)`) — an ordered list of renderers drawing into one `RenderTarget` (attachments with load/store ops and clear values): the backbuffer (null textures) or textures created with `TextureUsage::RenderTarget`. It computes the target's formats and prepares each renderer as it is added. Each pass clears its own target: the first pass writing it uses `LoadOp::Clear`, later ones `Load`. Begins/ends rendering (GL: a transient FBO for offscreen targets), sets viewport and scissor (the offscreen texture's full size), binds its resource sets
- **RenderGroup** (`src/engine/renderer/render_group.h`) — resource sets + renderers with no target, recorded inside a pass that is already begun. `RenderPass` is a target plus one group
- **IView** — a viewport with a camera; builds the `ViewContext`. `prepare(commands)` does per-frame updates/uploads and runs its offscreen passes (`View::addRenderPass`, offscreen targets only), outside any pass. `render(commands)` sets its viewport/scissor and records its render groups (`View::createRenderGroup`, against the backbuffer's formats) inside the scene's backbuffer pass. `MultiView` forwards both to its views
- **IScene** — top-level; manages views and owns the scene graph. Owns the one backbuffer pass per frame: `view->prepare`, then begins the backbuffer (cleared once, `Scene::setClearColour`), `view->render`, ends

Everything is recorded into an `ICommandList` (`include/medusa/graphics/command_list.h`), returned each frame by `IContext::next()` and submitted by `present()`. The GL command list runs each call immediately. Scissor is command-list state (always on inside a pass), not part of `PipelineState`.

`PipelineState` is the large value-type in `include/medusa/graphics/pipeline_state.h`. Pipelines (and their state) are defined in code by the view or pass that uses them, not in YAML. `PipelineStateParser` (key/value strings → `PipelineState`) is kept but currently unused.

### Asset Management

`AssetManager` (`src/engine/resources/asset_manager.h`) is the single access point. Assets are declared in `data/assets.yaml` and loaded on demand through type-specialized loaders:

| Loader | Library | Asset type |
|---|---|---|
| `ShaderLoader` | — | GLSL stages |
| `TextureLoader` | SDL2_image | PNG/JPG → `ITexture` |
| `ModelLoader` | assimp | OBJ/MTL → `IModel` |
| `FontLoader` | FreeType + msdfgen | TTF → per-glyph MSDF textures |

`IAssets` is only the `loadX` calls, implemented by both `AssetManager` and `AssetCache` (`src/engine/resources/asset_cache.h`), which keeps everything loaded through it alive. `engine->assets()` is the core cache (lives with the engine; fonts and shared assets), and each `Scene` has its own cache over `engine->assetManager()`, freed with the scene. The manager keeps only a weak registry, so caches share loaded assets. Generated textures are owned by whoever creates them. References between assets (e.g. `map_Kd` in a `.mtl`) are asset **keys** from the same location's `assets.yaml`, never file paths.

Asset locations are registered as `IAssetLocation` (directory or future packaged `.dat` zip). The YAML structure under `data/assets.yaml` groups resources by type (`models`, `shaders`, `textures`, `fonts`).

### Transform & Material Buffers (Instancing)

Transforms are stored in a central GPU-side `GenericArray<glm::mat4>` (ShaderStorage buffer). Each rendered object holds an index into this buffer rather than uploading a matrix per draw call. The `basic` vertex shader reads the matrix by index, enabling efficient batch/instanced rendering. Materials use the same pattern — an 80-byte `Material` struct in a ShaderStorage buffer, with the diffuse texture as a `uint32` index into the texture table.

### Font Rendering (MSDF)

Text is drawn without a geometry shader, as 6 vertices per character (`data/shaders/text_quad.vs`):
1. **Vertex shader** (`text_quad.vs`) — attribute-less; expands each character into a quad from the `Characters`, `Glyphs` and `Texts` buffers
2. **Fragment shader** (`text_msdf.fs` / `text_bitmap.fs`) — samples the glyph's atlas page through the texture table; MSDF applies a median filter for sharp edges at any scale

`FontLoader` calls FreeType to rasterize each glyph, then `msdfgen` to generate the signed-distance-field image, packed into atlas pages. Glyph data (`GlyphGPU`: size, bearing, UVs, unit range, advance, page texture index) is stored in a ShaderStorage buffer uploaded once per font. `TextBuffer` (`StaticText` / `DynamicText`) is drawn by a `TextRenderer`.

### Game Objects

`IEntity` → components (`TransformComponent`, `MeshComponent`, `ObjectComponent`). The scene graph (`ISceneGraph`) owns entities. `Scene` (`src/engine/game/scene.h`) is a level: it owns the scene graph, the `GeometryBuffer` (which owns the material SSBO), its `AssetCache` and the view, and `Scene::update` drives the scene graph; `Engine` tracks active scenes. Transform components push `glm::mat4` into the engine's transform buffer and hold the resulting index.

## Key Files

| Purpose | Path |
|---|---|
| Engine interface | `include/medusa/engine/engine.h` |
| Graphics interfaces | `include/medusa/graphics/` |
| Forward decls | `include/medusa/graphics_fwd.h` |
| Pipeline state (large) | `include/medusa/graphics/pipeline_state.h` |
| Command list / render targets | `include/medusa/graphics/command_list.h` |
| Asset manager | `src/engine/resources/asset_manager.h` |
| OpenGL context | `src/opengl/context_gl.h` / `context_gl.cpp` |
| Asset registry | `data/assets.yaml` |
| Shaders | `data/shaders/` (`basic`, `basic_wireframe`, `text_quad`, `text_msdf`, `text_bitmap`) |
| Test harness | `samples/gl_demo/gl_demo.cpp` |
| App entry point | `samples/gl_demo/main.cpp` |
| Build entry point | `CMakeLists.txt` (per-target files in `src/engine/`, `src/opengl/`, `samples/<name>/`) |

## Data & Configuration

- `config/medusa.config.yaml` — window dimensions (currently 1600×1200); `medusa.org` / `medusa.engine` name the per-user writable directory (`Platform::prefPath()`, `SDL_GetPrefPath`), defaulting to `com.medusa` / `Medusa` with an error logged
- `data/assets.yaml` — all named asset declarations; add new shaders/textures/models/fonts here
- `main` registers `../data/` as the asset location at startup (relative to the executable's directory, via `Engine::registerDirectory`); relative paths in YAML, shader stages included, are resolved against that root
