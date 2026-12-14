"""Build a relocatable DouZero ONNX local model component.

Output: dist/douzero-int8-<version>-<platform>-<arch>.zip.  The package contains
an isolated CPython runtime, numpy/onnxruntime, the NDJSON worker, the advisor
code and the three pre-trained position heads.
"""

from __future__ import annotations

import argparse
import hashlib
import json
import platform
import shutil
import subprocess
import sys
from pathlib import Path
from zipfile import ZIP_DEFLATED, ZipFile

ROOT = Path(__file__).resolve().parent
REPO = ROOT.parents[1]
COMPONENT_ID = "douzero-int8"
VERSION = "1.0.0"
DEPS = ("onnxruntime", "numpy", "flatbuffers", "packaging", "google")
IGNORE = shutil.ignore_patterns(
    "site-packages", "tests", "test", "__pycache__", "*.pyc", "idlelib", "tkinter",
    "turtledemo", "ensurepip",
)


def _host_target() -> tuple[str, str]:
    if sys.platform == "win32":
        return "win32", "x86_64"
    if sys.platform == "darwin":
        return "darwin", "arm64" if platform.machine().lower() == "arm64" else "x86_64"
    raise SystemExit(f"unsupported build host: {sys.platform}")


def _arguments():
    default_platform, default_arch = _host_target()
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--platform", default=default_platform, choices=["win32", "darwin"])
    parser.add_argument("--arch", default=default_arch)
    parser.add_argument("--python-exe", default=str(REPO / "engine" / ".venv" / ("Scripts/python.exe" if default_platform == "win32" else "bin/python")))
    parser.add_argument("--site-packages", default="")
    parser.add_argument("--models-dir", default=str(ROOT / "models"))
    parser.add_argument("--out", default=str(ROOT / "dist"))
    return parser.parse_args()


def _probe(python_exe: Path, expression: str) -> str:
    return subprocess.check_output([str(python_exe), "-c", expression], text=True).strip()


def _copy_windows_runtime(base: Path, runtime: Path) -> None:
    runtime.mkdir(parents=True)
    for pattern in ("python.exe", "python3*.dll", "vcruntime*.dll", "LICENSE.txt"):
        for source in sorted(base.glob(pattern)):
            shutil.copy2(source, runtime / source.name)
    if not (runtime / "python.exe").is_file():
        raise SystemExit(f"base interpreter has no python.exe: {base}")
    shutil.copytree(base / "DLLs", runtime / "DLLs", ignore=IGNORE)
    shutil.copytree(base / "Lib", runtime / "Lib", ignore=IGNORE)


def _copy_macos_runtime(base: Path, runtime: Path) -> None:
    runtime.mkdir(parents=True)
    shutil.copytree(base / "bin", runtime / "bin", symlinks=True)
    shutil.copytree(base / "lib", runtime / "lib", symlinks=True, ignore=IGNORE)
    if not (runtime / "bin" / "python3").is_file():
        raise SystemExit(f"base interpreter has no bin/python3: {base}")


def _copy_packages(stage: Path, site_packages: Path) -> None:
    if not site_packages.is_dir():
        raise SystemExit(f"site-packages not found: {site_packages}")
    version = "python" + _probe(Path(sys.executable), "import sys; print(f'{sys.version_info[0]}.{sys.version_info[1]}')")
    target = stage / "runtime" / "lib" / version / "site-packages"
    if not target.parent.is_dir():
        target = stage / "runtime" / "Lib" / "site-packages"
    target.mkdir(parents=True, exist_ok=True)
    for name in DEPS:
        source = site_packages / name
        if source.is_dir():
            shutil.copytree(source, target / name, ignore=IGNORE)


def _checksums(stage: Path) -> dict[str, str]:
    return {
        path.relative_to(stage).as_posix(): hashlib.sha256(path.read_bytes()).hexdigest()
        for path in sorted(stage.rglob("*"))
        if path.is_file()
    }


def _manifest(stage: Path, platform_name: str, arch: str) -> dict:
    return {
        "schemaVersion": 1,
        "id": COMPONENT_ID,
        "name": "DouZero ONNX",
        "version": VERSION,
        "platform": platform_name,
        "arch": arch,
        "runtime": "python-stdio",
        "entry": "worker.py",
        "python": "runtime/python.exe" if platform_name == "win32" else "runtime/bin/python3",
        "models": [{"id": COMPONENT_ID, "name": "DouZero ONNX"}],
        "checksums": _checksums(stage),
    }


def main() -> None:
    args = _arguments()
    platform_name, arch = args.platform, args.arch
    python_exe = Path(args.python_exe)
    site_packages = Path(args.site_packages).resolve() if args.site_packages else Path(
        _probe(python_exe, "import sysconfig; print(sysconfig.get_path('purelib'))")
    )
    models = Path(args.models_dir).resolve()
    output = Path(args.out).resolve()
    if not python_exe.is_file():
        raise SystemExit(f"python interpreter not found: {python_exe}")
    for name in ("landlord", "landlord_up", "landlord_down"):
        if not (models / f"{name}.onnx").is_file():
            raise SystemExit(f"missing model: {models / (name + '.onnx')}")
    base = Path(_probe(python_exe, "import sys; print(sys.base_prefix)"))
    stage = output / f"{COMPONENT_ID}-{VERSION}-{platform_name}-{arch}"
    archive_path = output / f"{stage.name}.zip"
    if stage.exists():
        raise SystemExit(f"staging path already exists; review it before rebuilding: {stage}")
    output.mkdir(parents=True, exist_ok=True)
    stage.mkdir()
    if platform_name == "win32":
        _copy_windows_runtime(base, stage / "runtime")
    else:
        _copy_macos_runtime(base, stage / "runtime")
    _copy_packages(stage, site_packages)
    shutil.copy2(ROOT / "component" / "worker.py", stage / "worker.py")
    shutil.copytree(ROOT / "component" / "douzero_advisor", stage / "douzero_advisor", ignore=IGNORE)
    shutil.copytree(models, stage / "models", ignore=shutil.ignore_patterns("*.pyc", "__pycache__"))
    if (ROOT / "THIRD_PARTY_NOTICES.md").is_file():
        shutil.copy2(ROOT / "THIRD_PARTY_NOTICES.md", stage / "THIRD_PARTY_NOTICES.md")
    manifest = _manifest(stage, platform_name, arch)
    (stage / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    with ZipFile(archive_path, "w", compression=ZIP_DEFLATED, compresslevel=6) as archive:
        for path in sorted(stage.rglob("*")):
            if path.is_file():
                archive.write(path, path.relative_to(stage).as_posix())
    print(json.dumps({
        "archive": str(archive_path),
        "bytes": archive_path.stat().st_size,
        "sha256": hashlib.sha256(archive_path.read_bytes()).hexdigest(),
        "files": len(manifest["checksums"]),
        "staging": str(stage),
        "python": str(python_exe),
        "basePrefix": str(base),
        "target": f"{platform_name}/{arch}",
    }))


if __name__ == "__main__":
    main()
