from __future__ import annotations

from dataclasses import dataclass


@dataclass
class AppEntry:
    """下拉框一行：采集用 id，展示用 name(id)，可选 PNG 图标。"""

    id: str
    name: str = ""
    icon_png: bytes | None = None
    app_type: str = ""

    def sort_key(self) -> tuple[int, str, str]:
        order = {"User": 0, "System": 1, "Internal": 2}
        return (
            order.get((self.app_type or "").strip(), 3),
            (self.name or self.id).lower(),
            self.id.lower(),
        )

    def display_text(self) -> str:
        name = (self.name or "").strip()
        ident = (self.id or "").strip()
        if name and ident and name != ident and not ident.startswith(name + "("):
            return f"{name}({ident})"
        return ident or name

    def search_text(self) -> str:
        return f"{self.name} {self.id} {self.display_text()}".lower()

    @classmethod
    def from_package(cls, package: str) -> "AppEntry":
        text = str(package or "").strip()
        return cls(id=text, name="")


def app_entry_id(item: object) -> str:
    if isinstance(item, AppEntry):
        return (item.id or "").strip()
    return str(item or "").strip()


def coerce_app_entries(items: list | None) -> list[AppEntry]:
    entries: list[AppEntry] = []
    for item in items or []:
        if isinstance(item, AppEntry):
            if item.id:
                entries.append(item)
            continue
        text = str(item or "").strip()
        if text:
            entries.append(AppEntry.from_package(text))
    return entries
