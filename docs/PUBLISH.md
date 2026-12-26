# Packaging the Windows distribution

Place Universal.toe, Camera.toe, UniversalBackground.tox, UBMask.dll and the three Runtime DLLs at the archive root and under Runtime respectively. Use the repository run.cmd. Copy Source/bootstrap.py, docs/origin.txt and docs/runtime.sha256 into Setup and Source/models into Setup/models.

Extract CPython 3.12.10 embed amd64 into Setup/python. Append ../models and ../deps on separate lines in python312._pth. Extract Windows CPython 3.12 wheels into Setup/deps, retaining metadata and licenses. Include numpy 2.5.5, ml_dtypes 0.7.0, protobuf 7.37.1, onnx 1.24.0, onnxsim 0.9.0, onnxruntime 1.32.0, paddle2onnx 1.3.1, flatbuffers 26.12.11, packaging 26.4 and typing_extensions 4.16.0.

Include Notices, the setup dependencies' notices, README files and license documents. Exclude model inputs and generated ONNX files. Extract to an empty writable directory and run run.cmd. Compare the 23 files with docs/runtime.sha256. Repeat with HTTPS unavailable.
