"""Package the DouZero extension around a built model component ZIP."""

from __future__ import annotations

import argparse
import hashlib
import json
from pathlib import Path
from zipfile import ZIP_DEFLATED, ZipFile

ROOT = Path(__file__).resolve().parent
VERSION = "1.5.0"
COMPONENT_ID = "douzero-int8"


def _arguments():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--component", default="", help="Path to a douzero-int8 component ZIP")
    parser.add_argument("--out", default="")
    return parser.parse_args()


def main() -> None:
    args = _arguments()
    if args.component:
        component = Path(args.component).resolve()
    else:
        candidates = sorted((ROOT / "dist").glob("douzero-int8-*-*.zip"))
        if len(candidates) != 1:
            raise SystemExit("build one component first or pass --component")
        component = candidates[0]
    if not component.is_file():
        raise SystemExit(f"component ZIP not found: {component}")
    component_bytes = component.read_bytes()
    with ZipFile(component) as archive:
        nested = json.loads(archive.read("manifest.json"))
    if nested.get("id") != COMPONENT_ID:
        raise SystemExit(f"unexpected nested component id: {nested.get('id')!r}")
    arch = {'x86_64': 'x64'}.get(nested['arch'], nested['arch'])
    platform_name = f"{'macos' if nested['platform'] == 'darwin' else 'windows'}-{arch}"
    manifest = {
        "schemaVersion": 2,
        "apiVersion": 1,
        "id": "douzero",
        "name": "斗地主辅助",
        "version": VERSION,
        "engines": {"gamepilot": ">=0.1.2"},
        "platforms": [platform_name],
        "publisher": "GamePilot",
        "description": "DouZero 本地斗地主辅助",
        "permissions": ["model.infer", "storage", "vision.read", "device.input"],
        "panels": [
            {
                "id": "table",
                "title": "斗地主",
                "renderer": "host",
                "view": "douzero.assistant.v1",
                "location": "right",
            }
        ],
        "commands": [{"id": "open-table", "title": "打开斗地主辅助", "panel": "table"}],
        "component": "component.zip",
        "modelComponent": COMPONENT_ID,
        "checksums": {"component.zip": hashlib.sha256(component_bytes).hexdigest()},
    }
    payload = {
        "extension.json": (json.dumps(manifest, ensure_ascii=False, indent=2) + "\n").encode("utf-8"),
        "component.zip": component_bytes,
    }
    output = Path(args.out).resolve() if args.out else ROOT / "dist" / f"douzero-extension-{VERSION}-{platform_name}.zip"
    output.parent.mkdir(parents=True, exist_ok=True)
    with ZipFile(output, "w", compression=ZIP_DEFLATED, compresslevel=6) as archive:
        for name, data in payload.items():
            archive.writestr(name, data)
    report = {
        "archive": str(output),
        "bytes": output.stat().st_size,
        "sha256": hashlib.sha256(output.read_bytes()).hexdigest(),
        "files": list(payload),
        "version": VERSION,
        "platform": platform_name,
        "permissions": manifest["permissions"],
        "component": str(component),
        "componentSha256": manifest["checksums"]["component.zip"],
        "componentBytes": len(component_bytes),
    }
    (ROOT / "dist" / "extension-build.json").write_text(json.dumps(report, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")
    print(json.dumps(report, ensure_ascii=False))


if __name__ == "__main__":
    main()
