# Startup verification

Tested on Windows x64 with TouchDesigner 2025.33230 on AMD Radeon RX 5700 XT.

In a restricted process, startup ended with exit code 3 before plugin load. The same Universal.toe in an ordinary interactive Windows user session opened and loaded UBMask.dll, ONNX Runtime and DirectML. The specific cause of the restricted process exit was not isolated.

A separate expanded scene with a temporary diagnostic Execute DAT cooked result and read stats after startup. The stock Banana.tif input produced result ID 1, output width 1280 and no mask operator errors. The active graph was dg_rvm512.onnx. No demo video was present. A valid inference on a placeholder can have an empty silhouette. This check covers startup and first inference only.

For the full local package launch from a normal desktop session using run.cmd after extraction. Keep the .toe beside the plugin and Runtime. The diagnostic DAT is excluded from all shipping scenes.
