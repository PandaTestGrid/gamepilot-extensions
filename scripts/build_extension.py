#!/usr/bin/env python3
"""Build a GamePilot extension ZIP and print a registry entry."""

from __future__ import annotations

import hashlib
import json
import sys
import zipfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DIST = ROOT / "dist"


def sha256(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def build(source: Path) -> dict:
    manifest_path = source / "extension.json"
    manifest = json.loads(manifest_path.read_text(encoding="utf-8"))
    if manifest.get("schemaVersion") != 2:
        raise SystemExit("extension.json 必须是 schemaVersion 2")
    files = sorted(
        path
        for path in source.rglob("*")
        if path.is_file()
        and path != manifest_path
        and "dist" not in path.parts
        and "__pycache__" not in path.parts
    )
    if not files:
        raise SystemExit("插件没有可打包文件")
    manifest["checksums"] = {str(path.relative_to(source)): sha256(path.read_bytes()) for path in files}
    DIST.mkdir(exist_ok=True)
    target = DIST / f"{manifest['id']}-{manifest['version']}.zip"
    with zipfile.ZipFile(target, "w", zipfile.ZIP_DEFLATED) as bundle:
        bundle.writestr("extension.json", json.dumps(manifest, ensure_ascii=False, indent=2))
        for path in files:
            bundle.write(path, str(path.relative_to(source)))
    raw = target.read_bytes()
    return {
        "id": manifest["id"],
        "name": manifest["name"],
        "version": manifest["version"],
        "apiVersion": manifest["apiVersion"],
        "platforms": manifest["platforms"],
        "permissions": manifest["permissions"],
        "description": manifest.get("description", ""),
        "publisher": manifest.get("publisher", ""),
        "download": f"REPLACE_WITH_RELEASE_URL/{target.name}",
        "sha256": sha256(raw),
        "size": len(raw),
    }


def main() -> None:
    if len(sys.argv) != 2:
        raise SystemExit("usage: build_extension.py <extension-dir>")
    source = (ROOT / sys.argv[1]).resolve() if not Path(sys.argv[1]).is_absolute() else Path(sys.argv[1])
    print(json.dumps(build(source), ensure_ascii=False, indent=2))


if __name__ == "__main__":
    main()
