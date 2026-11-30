# GlassEngine

A learning renderer in C++ and OpenGL 3.3. I wrote it by hand in early 2024 to understand how the graphics pipeline works under the hood of game engines.

Right now it opens a window and draws a rotating triangle, with vertex colors blended over a texture.

## What's inside

- A wrapper around the GLFW window: size, position, title and fullscreen toggle.
- `VAO`, `VBO`, `EBO`, `Shader` and `Texture` classes over raw OpenGL. Each vertex stores a position, a color and texture coordinates.
- Rendering on a separate thread, capped at 60 FPS. The main thread only handles window events.
- Each frame is drawn into an offscreen framebuffer and copied to the screen with `glBlitFramebuffer`, so the scene can render at a lower resolution than the window (the `unscale` setting).
- Orthographic projection that respects the window aspect ratio, model rotation with GLM.
- Custom `vec2`–`vec4` types for `char`, `int`, `float` and `double`.

## Controls

| Key | Action |
| --- | --- |
| F | Toggle fullscreen |
| Esc | Quit |

## Building

You need Windows and Visual Studio 2022 with the "Desktop development with C++" workload.

1. Open `GlassEngine.sln`.
2. Select the `Release` configuration and the `x64` platform.
3. Run the project. Shaders and the texture are loaded from the `assetc` folder relative to the working directory.

Dependency headers and prebuilt libraries are in `Libraries`, so there is nothing else to install.

## Structure

```
src/
  GsMainFn.cpp     entry point and render loop
  Window/          GLFW window wrapper
  Render/          VAO, VBO, EBO, shaders, textures
  Util/            vector types
  Filesys/         file reading
assetc/
  Shaders/         vertex and fragment shaders
  Textures/        texture
```

## Dependencies

- [GLFW](https://www.glfw.org/): window and input, zlib license.
- [glad](https://github.com/Dav1dde/glad): OpenGL function loader.
- [GLM](https://github.com/g-truc/glm): graphics math, MIT license.
- [stb_image](https://github.com/nothings/stb): image loading, public domain or MIT.
