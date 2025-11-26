# Simple Window template

Compiles for Windows with Glad, GLM, GLFW and Imgui for OpenGL 4.6 statically.

msys64 clang allows for address sanitizer on windows

```
mkdir build
cd build
set CC=C:\msys64\clang64\bin\clang.exe && set CXX=C:\msys64\clang64\bin\clang++.exe
cmake -DCMAKE_BUILD_TYPE=Debug ..

ninja && window_template.exe
```
