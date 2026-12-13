#!/system/bin/sh
SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
cd "${SCRIPT_DIR}" || exit 1

chmod +x ./perfdeck_daemon
setsid ./perfdeck_daemon >/data/local/tmp/perfdeck_daemon.log 2>&1 < /dev/null &

sleep 1
if pgrep -f perfdeck_daemon >/dev/null 2>&1; then
  echo "[PerfDeck] daemon started"
  exit 0
fi

echo "[PerfDeck] daemon start failed, check /data/local/tmp/perfdeck_daemon.log"
exit 1
