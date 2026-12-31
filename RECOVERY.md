# Recovery and validation

- The complete original LostIsland archive was recovered after the partial ZIP. All eleven original C++ implementation files and GLAD matched the earlier source archive byte-for-byte.
- The source tree in this package uses the portable recovery changes: a forward-compatible macOS OpenGL context, cross-platform audio loading with graceful missing-assets handling, and separated platform headers for core tests.
- Original gameplay and procedural graphics are unchanged. The source archive remains untouched.
- All 15 original required audio files are present in the private archive; the public staging package excludes their binary contents pending rights review and retains the original credit information.
- GLFW and GLM are installed on each platform rather than shipping machine-specific Windows library binaries.
- Nineteen screenshots were previously captured from the original C++ game loop and shaders using Linux headless EGL/OpenGL with scripted input. Advanced waves and outcomes were staged. See docs/CAPTURE_NOTES.md.
- GCC C++17 core tests passed 12/12 again on this staging package. The complete staged source was compiled and linked with the temporary headless EGL/GLFW shim and supplied GLM/GLFW headers, successfully rendering all 19 scenarios. All 19 resulting frames were pixel-identical to the previously captured originals. Audio was disabled. Native GLFW desktop builds on Windows, macOS and Linux are not yet verified. The included GitHub Actions workflow is configured to compile and run core tests for each OS once pushed. No CI result is claimed yet.
