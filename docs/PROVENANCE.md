# Source review for v1.0.0-beta.1

| Material | Finding and disposition |
|---|---|
| Source/controls.py, initialize.py, metrics.py | RC1 project parameter names, preset reconciliation, delayed callbacks and diagnostic formatting. No pasted upstream module or third-party header identified. Included under the scoped MIT grant with the original build and launch scripts and original documentation. |
| C++ engine, top wrapper, shim | The OBS reference classes use different preprocessing and output structures. The shim uses compiler intrinsics and ABI declarations. No complete copied class was identified. The record lacks a reliable fragment-by-fragment attribution trail for the adapter and SDK interaction. Held locally. |
| GLSL, embedded DATs and networks | The shader applies learned coefficients from RVM. The available history identifies reference implementations but does not establish a complete adaptation trail. Both networks embed these materials. Held locally with native sources. |
| Paddle schema | The schema retains PaddlePaddle authorship. Local generated protobuf bindings derive from the schema. Preserve the Apache text and annotations in the local set. Both files and conversion scripts remain local. |
| Toolchain | Static linkage includes compiler support and C++ runtime code. The local LLVM notice alone does not identify all linked objects. No binary or SDK header is published. |

MIT was selected for the listed original works because the grant is short and allows reuse with attribution. A possible copyleft derivative requires a separate analysis. Silence, file format conversion and missing notices confer no additional rights.

Upstream references: [MIT](https://opensource.org/license/mit), [Apache 2.0](https://www.apache.org/licenses/LICENSE-2.0), [RVM](https://github.com/PeterL1n/RobustVideoMatting), [MODNet](https://github.com/ZHKKKe/MODNet).
