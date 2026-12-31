# Build and run

## macOS
Install Apple's command line tools if needed:
```sh
xcode-select --install
```
With Homebrew installed:
```sh
brew install cmake glfw glm
cmake -S . -B build -DCMAKE_PREFIX_PATH="$(brew --prefix)"
cmake --build build --parallel
./build/lost_game
```
Run commands from the extracted project folder. OpenGL is deprecated on macOS, but the code requests a 3.3 core forward-compatible context.

## Windows (Visual Studio 2022 and vcpkg)
Install Visual Studio with Desktop development with C++, CMake and vcpkg. From PowerShell in the project folder, assuming vcpkg is already installed and VCPKG_ROOT points to it:
```powershell
& "$env:VCPKG_ROOT/vcpkg.exe" install glfw3:x64-windows glm:x64-windows
cmake -S . -B build -A x64 "-DCMAKE_TOOLCHAIN_FILE=$env:VCPKG_ROOT/scripts/buildsystems/vcpkg.cmake"
cmake --build build --config Release
.\build\Release\lost_game.exe
```

## Debian/Ubuntu
```sh
sudo apt update
sudo apt install build-essential cmake libglfw3-dev libglm-dev libgl1-mesa-dev
cmake -S . -B build
cmake --build build --parallel
./build/lost_game
```

## Tests (no graphics libraries required)
```sh
cmake -S . -B build-tests -DLOST_BUILD_GAME=OFF
cmake --build build-tests
ctest --test-dir build-tests --output-on-failure
```

The original complete private archive contains the audio files, but audio is deliberately omitted from this public-repository staging package pending rights review. For private local testing, copy the original archive's assets/audio files into this repository's assets/audio directory before building. See assets/audio/README.md. All build commands should be run from the repository root. The native build recipes have not yet been verified on all three operating systems.
