"""Validate registry/index.json without network access."""

from __future__ import annotations

import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
ALLOWED_PLATFORMS = {"macos-arm64", "macos-x64", "windows-arm64", "windows-x64", "linux-x64"}
SHA = re.compile(r"^[0-9a-f]{64}$")
ALLOWED_HOSTS = {"github.com", "objects.githubusercontent.com", "raw.githubusercontent.com"}


def validate(index: object) -> list[str]:
    errors: list[str] = []
    if not isinstance(index, dict) or index.get("schemaVersion") != 1 or not isinstance(index.get("extensions"), list):
        return ["registry must be {schemaVersion: 1, extensions: []}"]
    seen: set[str] = set()
    for position, entry in enumerate(index["extensions"]):
        prefix = f"extensions[{position}]"
        if not isinstance(entry, dict):
            errors.append(f"{prefix}: must be an object")
            continue
        ident = entry.get("id")
        if not isinstance(ident, str) or not ident:
            errors.append(f"{prefix}: missing id")
            continue
        if ident in seen:
            errors.append(f"{prefix}: duplicate id {ident}")
        seen.add(ident)
        platforms = entry.get("platforms")
        if not isinstance(platforms, list) or not platforms or set(platforms) - ALLOWED_PLATFORMS:
            errors.append(f"{prefix}: invalid platforms")
            continue
        assets = entry.get("assets")
        if assets is not None:
            if not isinstance(assets, list):
                errors.append(f"{prefix}: assets must be an array")
                continue
            asset_platforms = [asset.get("platform") for asset in assets if isinstance(asset, dict)]
            if sorted(asset_platforms) != sorted(platforms):
                errors.append(f"{prefix}: assets platforms must match platforms")
            for asset in assets:
                if not isinstance(asset, dict):
                    errors.append(f"{prefix}: invalid asset")
                    continue
                check_url(asset, f"{prefix}.asset", errors)
                check_digest(asset, f"{prefix}.asset", errors)
        else:
            check_url(entry, prefix, errors)
            check_digest(entry, prefix, errors)
    return errors


def check_url(entry: dict, prefix: str, errors: list[str]) -> None:
    from urllib.parse import urlparse

    url = entry.get("download")
    if not isinstance(url, str) or urlparse(url).scheme != "https" or urlparse(url).hostname not in ALLOWED_HOSTS:
        errors.append(f"{prefix}: invalid download URL")
    size = entry.get("size")
    if not isinstance(size, int) or size <= 0:
        errors.append(f"{prefix}: invalid size")


def check_digest(entry: dict, prefix: str, errors: list[str]) -> None:
    if not isinstance(entry.get("sha256"), str) or not SHA.match(entry["sha256"]):
        errors.append(f"{prefix}: invalid sha256")


def main() -> int:
    path = Path(sys.argv[1]) if len(sys.argv) > 1 else ROOT / "registry" / "index.json"
    errors = validate(json.loads(path.read_text(encoding="utf-8")))
    if errors:
        print("\n".join(errors), file=sys.stderr)
        return 1
    print(f"registry ok: {path}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
