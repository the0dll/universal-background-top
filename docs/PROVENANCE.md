# Implementation

top.cpp implements the TouchDesigner TOP interface. shim supplies ABI declarations for compilation without the MSVC runtime headers. engine.cpp manages DXGI adapter selection, session lifetime and frame queues. Compare [OBS ModelSelfie](https://github.com/obs-backgroundremoval/obs-backgroundremoval/blob/75e90ec0d25cb711b34a834dbb25ed3c43d95de9/src/models/ModelSelfie.h) for the upstream segmentation interface.

The [RVM guided filter](https://github.com/PeterL1n/RobustVideoMatting/blob/master/model/deep_guided_filter.py) predicts coefficients. Source/models/graphs.py exports intermediate tensors for GPU sampling. compose.glsl applies coefficients to source colors. Source contains editable TouchDesigner networks and embedded DATs. [TD RVM Bridge](https://github.com/Todd9/touchdesigner-rvm-bridge#license-and-credits) is a related integration.
