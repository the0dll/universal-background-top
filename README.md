# Universal Background TOP

[Русский](README.ru.md) · [Build](BUILD.md) · [Models](docs/MODELS.md) · [Changelog](CHANGELOG.md) · [Contributing](CONTRIBUTING.md) · [Release notes](docs/RELEASE.md)

Separate people from a live camera or recorded video in TouchDesigner. Connect one TOP and use the output as a premultiplied cutout for compositing or as a grayscale mask for downstream effects. Inference runs locally through ONNX Runtime and DirectML.

## Quick start

**v1.0.0-beta.1 is a partial source release.** It contains the original control DAT scripts, launch and build scripts, documentation and runtime checksums. The native plugin, shaders, networks, weights and DLLs remain outside this release pending provenance review. This checkout alone cannot run the TOP. The workflow below describes the complete local RC1 package.

1. Extract the full Windows package to a writable folder. Keep UBMask.dll and the entire Runtime directory beside the project.
2. Open Universal.toe or run.cmd. Select **/project1/motion → File** and choose footage of a person. The built-in TouchDesigner placeholder may produce an empty mask.
3. On UniversalBackground press **Background → Reset State**. Wait for the first mask, check **Info → Device** and view **result**. Switch Output to Mask to inspect hair and hands.
4. For live input open Camera.toe and choose a device on camera. In your own saved project copy UBMask.dll and Runtime beside the .toe, drag in UniversalBackground.tox and connect a TOP. Keep the output cooking.

## Requirements and GPU compatibility

Windows x64, AVX and F16C CPU, DirectML-capable GPU and TouchDesigner. Tested with **AMD Radeon RX 5700 XT**, TouchDesigner **2025.33230**, ONNX Runtime 1.22.0 and DirectML 1.15.4. Other AMD cards, NVIDIA and Intel are experimental and unverified. There is no CPU fallback.

## Background controls

| Preset | Model | Precision | Edge Refinement / Predicted Foreground | Feather |
|---|---|---|---|---:|
| Performance | Lite | FP32 | Off / Off | 0 |
| Balanced (default) | RVM 512 | Auto | On / On | 0.15 |
| Quality | RVM 768 | FP16 | On / On | 0.15 |

**Preset** sets Async Matched, automatic Mask FPS and zero Erode / Dilate in all three profiles. Editing a profile field selects Custom. Device and Output are independent.

| Parameter | Use |
|---|---|
| Device | Auto tries hardware adapters in DXGI order until a session opens. Manual selection limits inference to one GPU. Switching can stall briefly and clears state. Reopen after hardware changes. |
| Model | Selfie 256×256 and PP-HumanSeg V2 Lite 256×144 segment people. Robust Video Matting (RVM) tracks state across frames. MODNet estimates a portrait matte. Both matting models offer 512×288 and 768×448. |
| Precision | Auto uses FP32 for all six configurations. FP16 reloads a half-precision graph and clears history. Select FP32 manually if FP16 fails. |
| Processing | Sync waits for inference. Async Realtime uses the latest mask on current video and may trail motion. Async Matched holds a completed image with its corresponding mask and color correction, adding delay. Output can be empty until the first result. |
| Mask FPS | Auto, 15, 24, 30 or 60 inference starts per second, subject to cook timing. Busy workers skip frames. A cap can reuse masks even in Sync. |
| Output | RGBA multiplies all four channels by the mask. Mask produces opaque grayscale. Both use source dimensions and RGBA8. |
| Edge Refinement | RVM uses a Deep Guided Filter. Other models sharpen bilinearly sampled alpha using nearby colors. |
| Predicted Foreground | RVM RGBA only. Adds predicted RGB correction before premultiplication. Color may shift inside the subject. Changing graphs resets history. |
| Feather | 0 to 1 blends alpha toward a weighted 3×3 average. Try 0.15 for hair. |
| Erode / Dilate | −1 to +1 blends toward the local minimum or maximum. Try −0.15 for halos. Large adjustments can erase detail or reveal background. |
| Reset State | Clear history after seeking, replacing media or switching sources within a TOP. Model, input operator ID and size changes trigger a reset. |
| Reset Parameters | Restore Balanced and RGBA. |

## Info and troubleshooting

**Device**, **Backend** and **Active Precision** identify the session. **Project FPS** is the target rate. **Mask FPS** counts published masks. **Inference Time** measures the latest model run. **Video Latency** estimates sample age in Matched, excluding camera and display delay. **VRAM** reports process usage. **Status** shows readiness or errors. Some fields wait for the first result.

For a blank output check the input and Status, try Auto, FP32 and Reset State. Restore missing files from the same package and restart after replacing UBMask.dll. Check camera activity and reset after reconnection. Identical samples can reuse a mask. Skipped frames can change recurrent results.

## Radeon RX 5700 XT timings

0.9.1 benchmark, automatic device, Sync, RGBA, refined edges and RVM foreground enabled. Medians of 34 accepted frames per row after warm-up. Run measures inference including tensor transfers. TOP measures internal C++ execution excluding downstream rendering and GLSL.

| Model | Run (ms) | TOP (ms) |
|---|---:|---:|
| Selfie FP32 | 1.424 | 2.279 |
| Lite FP32 | 1.545 | 2.253 |
| RVM 512 FP32 | 16.346 | 18.670 |
| RVM 768 FP16 | 24.876 | 29.434 |
| MODNet 512 FP32 | 11.234 | 12.554 |
| MODNet 768 FP32 | 16.481 | 18.631 |

## Reports

Open Issues and choose Bug report, Feature request or GPU compatibility. Include a minimal network, build, driver, active GPU, model, precision and observed Status. Remove private paths from logs. Reports from untested GPUs are welcome.

## Licensing

[MIT](LICENSE.md) applies to original documentation, issue forms, build.cmd, run.cmd and the three control scripts. The [provenance review](docs/PROVENANCE.md) records why the native adapter, shader and networks are withheld. The Selfie export chain, PP-HumanSeg parameters and RVM weight permissions remain unresolved. MODNet attribution and modification notices, SDK scope, DirectML terms and static library notices are tracked in the [audit](LICENSE-AUDIT.md). Silence from a rights holder grants no permission.

## Verification and credits

[Startup test](docs/STARTUP.md) · [GPU report](.github/ISSUE_TEMPLATE/gpu.yml)

Thanks to MediaPipe, OBS Background Removal, PaddlePaddle, Robust Video Matting, MODNet, Xenova, TD RVM Bridge, Derivative, Microsoft and LLVM-MinGW. See the audit for links and individual terms.
