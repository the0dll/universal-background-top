# Build scope

This beta exposes the build commands and the three readable control DATs. The scripts rely on a separately obtained TouchDesigner installation, CPUMemoryTOP headers, native sources, compatibility headers and expanded scenes. The latter three remain outside this public snapshot. The build cannot complete from this checkout.

The local reference uses TouchDesigner 2025.33230, LLVM-MinGW UCRT x86_64 20250305 and the native headers from [ONNX Runtime DirectML 1.22.0](https://www.nuget.org/packages/Microsoft.ML.OnnxRuntime.DirectML/1.22.0). build.cmd compiles the ABI wrapper with the MSVC target and links the engine against DXGI. run.cmd opens Universal.toe in a complete installation.

Source/controls.py handles preset transitions and resets. Source/initialize.py schedules reconciliation. Source/metrics.py reads the component's internal nodes. These files are TouchDesigner DAT bodies. Standalone Python lacks their host context.

See [startup verification](docs/STARTUP.md) and [runtime provenance](docs/MODELS.md).
