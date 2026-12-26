"""Prepare missing DirectML graphs in a private staging directory."""
import hashlib
import os
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile
import time
import urllib.request
import zipfile

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
RUNTIME = ROOT / "Runtime"
SCRIPTS = HERE / "models"
SOURCES = {
    "selfie.onnx": "https://raw.githubusercontent.com/obs-backgroundremoval/obs-backgroundremoval/75e90ec0d25cb711b34a834dbb25ed3c43d95de9/data/models/selfie_segmentation.onnx",
    "lite.zip": "https://paddleseg.bj.bcebos.com/dygraph/pp_humanseg_v2/portrait_pp_humansegv2_lite_256x144_smaller/portrait_pp_humansegv2_lite_256x144_inference_model_with_softmax.zip",
    "rvm.onnx": "https://github.com/PeterL1n/RobustVideoMatting/releases/download/v1.0.0/rvm_mobilenetv3_fp32.onnx",
    "mod.onnx": "https://huggingface.co/Xenova/modnet/resolve/main/onnx/model.onnx",
}


def checksum(path):
    with path.open("rb") as stream:
        return hashlib.file_digest(stream, "sha256").hexdigest()


def download(name, target, digest):
    for attempt in range(3):
        try:
            print("Downloading", name, flush=True)
            with urllib.request.urlopen(SOURCES[name], timeout=90) as response:
                if not response.url.startswith("https://"):
                    raise ValueError("Insecure redirect")
                with target.open("wb") as output:
                    shutil.copyfileobj(response, output)
            if checksum(target) != digest:
                raise ValueError(f"SHA-256 mismatch: {name}")
            return
        except OSError:
            if attempt == 2:
                raise
            time.sleep(2 ** attempt)


def prepare(work, missing):
    inputs = {}
    for line in (HERE / "origin.txt").read_text().splitlines():
        fields = line.split()
        inputs[Path(fields[0]).name] = fields[-1]
    stage = work / "Runtime"
    stage.mkdir()
    scripts = []

    def fetch(name):
        target = work / name
        download(name, target, inputs[name])
        return target

    bases = {name.removeprefix("half_") for name in missing}
    if "selfie.onnx" in bases:
        fetch("selfie.onnx").replace(stage / "selfie.onnx")
    if "lite.onnx" in bases:
        with zipfile.ZipFile(fetch("lite.zip")) as archive:
            archive.extractall(work / "lite")
        scripts.extend(["prefix", "lite"])
    if any("rvm" in name for name in bases):
        fetch("rvm.onnx")
        scripts.extend(["prepare", "graphs"])
    if any(name.startswith("mod") for name in bases):
        fetch("mod.onnx")
        if "prepare" not in scripts:
            scripts.append("prepare")
    if any(name.startswith("half_") for name in missing):
        scripts.append("convert")
    for step in scripts:
        print("Preparing", step, flush=True)
        subprocess.run([sys.executable, "-I", "-B", str(SCRIPTS / (step + ".py"))],
                       cwd=work, check=True)

    import onnx
    for name in missing:
        onnx.checker.check_model(str(stage / name), full_check=True)
    for name in missing:
        os.replace(stage / name, RUNTIME / name)


def main():
    names = [Path(line.split()[1]).name for line in (HERE / "runtime.sha256").read_text().splitlines()]
    missing = {name for name in names if not (RUNTIME / name).is_file() or not (RUNTIME / name).stat().st_size}
    if not missing:
        return
    if any(not name.endswith(".onnx") for name in missing):
        raise RuntimeError("Missing runtime DLL. Extract the complete Windows ZIP again.")
    with tempfile.TemporaryDirectory(dir=ROOT) as folder:
        prepare(Path(folder), missing)
    print("All 20 graphs are ready.")


if __name__ == "__main__":
    main()

