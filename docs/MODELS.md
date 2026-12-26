# First launch

run.cmd calls the embedded CPython interpreter with isolated imports. Setup/bootstrap.py fetches [Selfie](https://github.com/obs-backgroundremoval/obs-backgroundremoval/tree/75e90ec0d25cb711b34a834dbb25ed3c43d95de9/data/models), [PP-HumanSeg](https://github.com/PaddlePaddle/PaddleSeg/blob/release/2.8/contrib/PP-HumanSeg/README.md), [RVM](https://github.com/PeterL1n/RobustVideoMatting/releases/tag/v1.0.0) and [MODNet](https://huggingface.co/Xenova/modnet) when needed. [Input hashes](origin.txt) are checked before parsing.

prefix.py and lite.py export the portrait model. prepare.py specializes shapes. graphs.py exports RVM coefficient and foreground atlases. convert.py produces FP16 variants. [Runtime manifest](runtime.sha256) lists the expected outputs. Keep the Runtime folder and the DLLs together. If a DLL is missing, extract the full archive again.
