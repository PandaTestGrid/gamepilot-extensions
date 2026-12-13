"""将性能数据导出为 CSV 并通过 HTTP POST（multipart/form-data）上传到服务器。"""

from __future__ import annotations

from log import log

from .http_transport import DEFAULT_USER_AGENT, post_bytes


class PerformanceHttpUploader:

    _BOUNDARY = "----PerfDeckFormBoundary7MA4YWxkTrZu0gW"
    _DEFAULT_TIMEOUT = 120.0

    @staticmethod
    def _safe_csv_filename(case_name: str) -> str:
        base = (case_name or "").strip() or "performance"
        if not base.lower().endswith(".csv"):
            base = f"{base}.csv"
        return base

    @staticmethod
    def _build_multipart_body(
        *,
        csv_filename: str,
        csv_bytes: bytes,
        screenshot_bytes: bytes | None,
        boundary: str,
    ) -> tuple[str, bytes]:
        crlf = b"\r\n"
        chunks: list[bytes] = [
            f"--{boundary}".encode() + crlf,
            f'Content-Disposition: form-data; name="file"; filename="{csv_filename}"'.encode()
            + crlf,
            b"Content-Type: text/csv; charset=utf-8" + crlf,
            crlf,
            csv_bytes + crlf,
        ]
        if screenshot_bytes is not None:
            chunks.extend(
                [
                    f"--{boundary}".encode() + crlf,
                    b'Content-Disposition: form-data; name="screenshot"; filename="screenshot.zip"'
                    + crlf,
                    b"Content-Type: application/octet-stream" + crlf,
                    crlf,
                    screenshot_bytes + crlf,
                ]
            )
        chunks.append(f"--{boundary}--".encode() + crlf)
        body = b"".join(chunks)
        content_type = f"multipart/form-data; boundary={boundary}"
        return content_type, body

    @staticmethod
    def upload_performance_csv(
        *,
        case_name: str,
        server_url: str,
        csv_bytes: bytes,
        screenshot_bytes: bytes | None = None,
        timeout: float | None = None,
    ) -> None:
        """
        multipart POST：``file`` 为 CSV 字节；若有截图包则 ``screenshot`` 为 zip 原始字节。
        """
        url = server_url.strip()
        if not url:
            raise ValueError("服务器地址为空")

        filename = PerformanceHttpUploader._safe_csv_filename(case_name)
        content_type, body = PerformanceHttpUploader._build_multipart_body(
            csv_filename=filename,
            csv_bytes=csv_bytes,
            screenshot_bytes=screenshot_bytes,
            boundary=PerformanceHttpUploader._BOUNDARY,
        )

        t = timeout if timeout is not None else PerformanceHttpUploader._DEFAULT_TIMEOUT
        try:
            code, raw = post_bytes(
                url,
                body,
                headers={
                    "Content-Type": content_type,
                    "User-Agent": DEFAULT_USER_AGENT,
                },
                timeout=t,
            )
        except RuntimeError as e:
            log(str(e))
            raise

        log(
            f"上传成功: HTTP {code}，服务器响应片段: {raw.decode('utf-8', errors='replace')[:200]!r}"
        )
