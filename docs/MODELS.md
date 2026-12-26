# Model inputs and transformations

[Input hashes](origin.txt) · [Runtime hashes](runtime.sha256) · [Terms](../LICENSE-AUDIT.md)

Use an empty working directory with Runtime and the contents of Source/models. The developer scripts require Python, NumPy, ONNX, onnxsim, protobuf and the Paddle2ONNX native extension. Graph rewrites depend on exact input node identifiers.

* Copy the OBS Selfie graph to Runtime/selfie.onnx.
* Extract lite.zip under lite. Run prefix.py then lite.py to fix adaptive pooling and export the softmax graph.
* Place rvm.onnx and mod.onnx in the working directory. Run prepare.py, ratio.py and fix.py for fixed spatial dimensions, recurrent state and Resize compatibility. Run graphs.py to export guided and foreground atlases.
* Run convert.py once after all ten FP32 graphs exist. It keeps float interfaces and generates ten half-precision variants. Compare filenames and digests before packaging. Different simplifier versions can change serialized graphs.

The runtime also needs both ORT DLLs and DirectML.dll at the paths specified in the manifest.
