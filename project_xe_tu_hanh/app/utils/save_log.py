import os
from datetime import datetime

class SimpleLog:
    def __init__(self, base_folder="logs", name="app"):
        self.base_folder = base_folder
        self.name = name
        os.makedirs(self.base_folder, exist_ok=True)

    def _get_log_path(self):
        """Trả về đường dẫn file log theo ngày: logs/app_2025-12-02.txt"""
        today = datetime.now().strftime("%Y-%m-%d")
        filename = f"{self.name}_{today}.txt"
        return os.path.join(self.base_folder, filename)

    def write_log(self, msg):
        """Ghi log vào file theo ngày."""
        log_path = self._get_log_path()
        timestamp = datetime.now().strftime("%Y-%m-%d %H:%M:%S")

        with open(log_path, "a", encoding="utf-8") as f:
            f.write(f"{timestamp} - {msg}\n")

    def info(self, msg):
        self.write_log(f"[INFO] {msg}")

    def error(self, msg):
        self.write_log(f"[ERROR] {msg}")

    def debug(self, msg):
        self.write_log(f"[DEBUG] {msg}")