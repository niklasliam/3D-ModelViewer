# 3D Model Viewer

**C++20 · OpenGL 4.5 · GLSL · Solo project, third semester**

![A textured cube and a white light marker against a mountain lake skybox](docs/media/scene.png)

[View the 12-second camera demo (MP4, 12.6 MB)](docs/media/viewer-demo.mp4?raw=true)

I built a small real-time renderer to learn how camera motion, lighting and textures work together. Move around a rotating, textured cube and watch the highlight shift as your viewing angle changes. The scene uses [geometry defined in C++](includes/Mesh.h). Loading external model files is outside the scope of this version.

## Explore the scene

| Input | Action |
| --- | --- |
| Mouse | Look around |
| W / S | Move forward or backward |
| A / D | Strafe left or right |
| Esc | Close the viewer |

## Inside a frame

The [render loop](src/Engine.cpp) updates the camera and draws the scene using separate shader programs for the object, light source and skybox.

- **Camera and motion.** The [camera](src/Camera.cpp) scales movement by frame time so travel speed stays consistent across frame rates. The [model transform](src/Transform.cpp) uses elapsed time to rotate the cube independently of the camera.
- **Surface lighting.** The [fragment shader](shaders/default.frag) blends two textures in an 80/20 ratio. Ambient light keeps shadowed faces visible, diffuse light depends on the surface normal, and the specular term depends on the viewer's position.
- **Skybox.** The [skybox pass](src/SkyBox.cpp) keeps the rotation from the view matrix and drops translation. This lets you turn toward a different part of the background without moving closer to it. The pass temporarily disables depth writes and restores the depth state afterward.

![The same cube viewed from above, with its right face lit and its left face in shadow](docs/media/lighting.png)

*The white cube marks the light position. In this view, the face pointing toward it catches more light, while the opposite side stays dim.*

## Build and run on Windows

Use Visual Studio 2022 with Desktop development with C++, the v143 toolset and a Windows SDK. Running the viewer requires an OpenGL 4.5-capable graphics driver.

1. Clone the repository. It includes GLAD, GLM, stb_image and the GLFW headers.
2. Get the [GLFW 3.4 Windows 64-bit binaries](https://github.com/glfw/glfw/releases/tag/3.4). From the Visual C++ 2022 library folder, copy **glfw3dll.lib** and **glfw3.dll** into a new **libs** folder beside the solution file.
3. Open **3D-ModelViewer.sln**, select **Release | x64** and build. The post-build step copies the DLL beside the executable.
4. Start with **Ctrl+F5**. The viewer locates shaders and textures relative to the executable. For a portable copy, place the EXE and GLFW DLL in bin/ alongside sibling shaders/ and textures/ folders. Extract the full archive before starting the viewer.

From a Visual Studio Developer PowerShell in the repository root, the equivalent commands are:

~~~powershell
msbuild .\3D-ModelViewer.sln /t:Rebuild /p:Configuration=Release /p:Platform=x64
Set-Location .\3D-ModelViewer
..\x64\Release\3D-ModelViewer.exe
~~~

For a hidden rendering check, run the executable with **--test-frame**. It samples 225 pixels after two warm-up frames and fails on a uniform frame or an OpenGL error.
