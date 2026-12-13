from __future__ import annotations

import shutil
import zipfile
from pathlib import Path
from typing import Any

from database import find_session_db_path
from database.session_load import load_session_samples, load_session_screenshots
from database.store import DatabaseStore
from log import log
from paths import default_database_dir
from session import sanitize_session_id


class RecoveryExporter:
    """从默认会话库目录（``default_database_dir()``）解析会话 SQLite，导出 CSV 与截图 zip。"""

    @staticmethod
    def _write_screenshot_bundle_zip(
        base_dir: Path, export_name: str, screenshot_paths: dict[int, str]
    ) -> Path | None:
        if not screenshot_paths:
            return None
        bundle = f"{export_name}_screenshot"
        case_dir = base_dir / bundle
        if case_dir.exists():
            shutil.rmtree(case_dir)
        case_dir.mkdir(parents=True, exist_ok=True)

        seen_resolved: set[str] = set()
        for src in screenshot_paths.values():
            src_p = Path(src)
            try:
                resolved = str(src_p.resolve())
            except OSError:
                resolved = str(src_p)
            if resolved in seen_resolved:
                continue
            seen_resolved.add(resolved)
            if not src_p.is_file():
                log(f"导出截图跳过（文件不存在）: {src_p}")
                continue
            shutil.copy2(src_p, case_dir / src_p.name)

        zip_path = base_dir / f"{bundle}.zip"
        if zip_path.exists():
            zip_path.unlink()
        with zipfile.ZipFile(zip_path, "w", compression=zipfile.ZIP_DEFLATED) as zf:
            for f in sorted(case_dir.iterdir()):
                if f.is_file():
                    zf.write(f, arcname=f"{bundle}/{f.name}")
        return zip_path

    @staticmethod
    def export_session(session_id: str, output_dir: str | Path) -> int:
        """导出 ``session_id`` 对应会话到 ``output_dir``；返回进程退出码（0/1/2）。"""
        try:
            sid = sanitize_session_id(str(session_id).strip())
        except ValueError as e:
            log(f"--recovery 参数无效: {e}")
            return 2

        base = Path(output_dir).expanduser()
        base.mkdir(parents=True, exist_ok=True)
        try:
            base = base.resolve()
        except OSError:
            pass

        try:
            db_path = find_session_db_path(default_database_dir(), sid)
        except Exception as e:
            log(f"--recovery 失败（找不到会话库）: {e}")
            return 1

        meta: dict[str, Any] = {
            "case_name": sid,
            "device_id": "",
            "platform": "",
            "package": "",
            "test_mode": "",
        }
        store = DatabaseStore(db_path)
        try:
            snap = store.load_session_snapshot()
            if snap is not None:
                meta["case_name"] = (snap.case_name or "").strip() or sid
                meta["device_id"] = snap.device_id
                meta["platform"] = snap.platform
                meta["package"] = snap.package_name
                meta["test_mode"] = snap.test_mode
        finally:
            store.close()

        try:
            samples, _ = load_session_samples(session_id=sid, platform=str(meta.get("platform") or ""))
            screenshot_paths = load_session_screenshots(session_id=sid)
        except Exception as e:
            log(f"--recovery 失败（读取性能数据）: {e}")
            return 1

        if not samples:
            log(f"--recovery: 会话 {sid} 无性能数据")
            return 1

        export_name = str(meta.get("case_name") or sid).strip() or sid
        csv_path = base / f"{export_name}.csv"

        from metric import MetricRegistry
        from exporters.csv_exporter import PerformanceCsvExporter

        # 保证导出列名使用对应平台的 csv_column（含 windows）
        platform = str(meta.get("platform") or "").strip().lower()
        if platform:
            registry = MetricRegistry.get_instance()
            registry.clear()
            registry.register(MetricRegistry.get_static_defs_for_platform(platform))

        PerformanceCsvExporter.export(
            meta, samples, csv_path,
            screenshot_paths_by_time=screenshot_paths or None,
        )
        log(f"恢复导出 CSV: {csv_path}")

        zip_path = RecoveryExporter._write_screenshot_bundle_zip(
            base, export_name, screenshot_paths
        )
        if zip_path is not None:
            log(f"恢复导出截图包: {zip_path}")

        log(f"HAPPY_PERF_RECOVERY_OK session_id={sid} output_dir={base}")
        return 0

    @staticmethod
    def mark_session_recovered_after_gui_export(session_id: str) -> None:
        """GUI 成功导出后将会话库标为 RECOVERED。"""
        try:
            sid = sanitize_session_id(str(session_id).strip())
        except ValueError:
            return
        try:
            db_path = find_session_db_path(default_database_dir(), sid)
        except Exception:
            return
        store = DatabaseStore(db_path)
        try:
            store.mark_recovered()
        except Exception:
            pass
        finally:
            store.close()
