# Build on Windows x64

Install TouchDesigner 2025.33230 with its C++ samples. Extract [LLVM-MinGW UCRT x64](https://github.com/mstorsjo/llvm-mingw/releases/tag/20250305) and [ONNX Runtime DirectML](https://www.nuget.org/packages/Microsoft.ML.OnnxRuntime.DirectML/1.22.0) beside the checkout as llvm-mingw-20250305-ucrt-x86_64 and ort respectively. Run build.cmd at the repository root. The first compilation targets the MSVC ABI for the TOP interface. The second links the engine into UBMask.dll.

Use TouchDesigner bin tools toeexpand and toecollapse for project round trips. Run toecollapse Universal.toe in Source with Universal.toe.dir and Universal.toe.toc together. Repeat for Camera.toe. Save /project1/UniversalBackground as UniversalBackground.tox from the network editor. Place the projects alongside UBMask.dll and Runtime in a writable directory. See [model preparation](docs/MODELS.md).
