# Third-party terms

[License scope](LICENSE.md) · [Input identifiers](docs/origin.txt)

* [Selfie export](https://github.com/obs-backgroundremoval/obs-backgroundremoval/blob/75e90ec0d25cb711b34a834dbb25ed3c43d95de9/data/models/selfie_segmentation.onnx). The OBS snapshot identifies the ONNX file. The MediaPipe code license alone does not establish a grant for this export.
* [PP-HumanSeg V2 Lite](https://github.com/PaddlePaddle/PaddleSeg/blob/release/2.8/contrib/PP-HumanSeg/README.md). PaddlePaddle Authors retain copyright in the schema and generated bindings. See [Apache 2.0](Notices/Apache-2.0.txt). The separate [Softmax parameter archive](https://paddleseg.bj.bcebos.com/dygraph/pp_humanseg_v2/portrait_pp_humansegv2_lite_256x144_smaller/portrait_pp_humansegv2_lite_256x144_inference_model_with_softmax.zip) needs a grant covering its contents.
* [RVM](https://github.com/PeterL1n/RobustVideoMatting/releases/tag/v1.0.0). The project explicitly describes its code under [GPLv3](Notices/RVM-GPL-3.0.txt). The release weights predate the code license change. Confirm the scope for MobileNetV3 parameters before mirroring transformed graphs.
* [MODNet](https://github.com/ZHKKKe/MODNet#license), Zhang et al., via [Xenova](https://huggingface.co/Xenova/modnet). Apache 2.0. Changes include fixed shapes, simplification and half precision.
* [ORT](Notices/ort-LICENSE) and [DirectML](Notices/dml-LICENSE.txt) retain Microsoft terms. Ship the corresponding third-party notices. DirectML distribution is limited to applications under its Windows/Xbox terms.
* Obtain SDK headers from TouchDesigner under [Derivative terms](Notices/Derivative.txt). The adapter includes the SDK by reference. [LLVM](Notices/LLVM.txt) terms apply to covered toolchain material.

The native adapter passes TOP buffers to DirectML through ONNX Runtime. The shader samples coefficient planes produced by the ONNX graph. See [implementation notes](docs/PROVENANCE.md).
