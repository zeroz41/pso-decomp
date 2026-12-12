#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
REPO_ROOT="$(cd "$SCRIPT_DIR/../.." && pwd)"

APP_PATH="$REPO_ROOT/build/ios-sim/RelWithDebInfo-iphonesimulator/pso_ios.app"
DEVICE_QUERY=""
BUNDLE_ID="com.psodecomp.psoios"
ISO_COPY=""
RESET_SAVES=0
GCN_INPUT_SPEC=""

usage() {
  cat <<'EOF'
Usage: run_simulator.sh [options]

Install and launch pso_ios.app on an iOS Simulator.

Options:
  --app <path>          Path to pso_ios.app
                        (default: build/ios-sim/RelWithDebInfo-iphonesimulator/pso_ios.app)
  --device <name|udid>  Simulator name or UDID (default: first booted simulator)
  --bundle-id <ID>      Bundle identifier (default: com.psodecomp.psoios)
  --iso <path>          Copy a .ciso/.iso into the app's Documents/ before launch
                        (only needed when built with --no-bundle-iso)
  --reset-saves         Delete Documents/memcard_a.raw and Documents/log.txt before launch
  --gcn-input <spec>    Optional SIMCTL_CHILD_GCN_INPUT script string
  -h, --help            Show this help text
EOF
}

while [[ $# -gt 0 ]]; do
  case "$1" in
    --app)         APP_PATH="${2:-}"; shift 2 ;;
    --device)      DEVICE_QUERY="${2:-}"; shift 2 ;;
    --bundle-id)   BUNDLE_ID="${2:-}"; shift 2 ;;
    --iso)         ISO_COPY="${2:-}"; shift 2 ;;
    --reset-saves) RESET_SAVES=1; shift ;;
    --gcn-input)   GCN_INPUT_SPEC="${2:-}"; shift 2 ;;
    -h|--help)     usage; exit 0 ;;
    *)
      echo "error: unknown option: $1" >&2
      usage >&2
      exit 1
      ;;
  esac
done

if [[ ! -d "$APP_PATH" ]]; then
  echo "error: app bundle not found at: $APP_PATH" >&2
  echo "Run ios/scripts/build_ios.sh --target sim first." >&2
  exit 1
fi

read -r UDID STATE NAME < <(
  xcrun simctl list devices available -j | python3 -c '
import json, sys
query = sys.argv[1]
data = json.load(sys.stdin)
devices = []
for rt, devs in data.get("devices", {}).items():
    for d in devs:
        if d.get("isAvailable", False):
            devices.append(d)
match = None
if not query:
    booted = [d for d in devices if d.get("state") == "Booted"]
    if booted:
        match = booted[0]
else:
    for d in devices:
        if d.get("udid") == query or d.get("name") == query:
            match = d
            break
    if not match:
        q = query.lower()
        for d in devices:
            if q in d.get("name", "").lower():
                match = d
                break
if not match:
    sys.exit(1)
print(match["udid"], match.get("state", "Shutdown"), match.get("name", ""))
' "$DEVICE_QUERY"
) || {
  if [[ -z "$DEVICE_QUERY" ]]; then
    echo "error: no booted iOS Simulator found. Boot one in Simulator.app or pass --device \"<name>\"" >&2
  else
    echo "error: no available iOS Simulator matching '$DEVICE_QUERY'" >&2
  fi
  exit 1
}

echo "==> Target simulator: $NAME ($UDID, $STATE)"
if [[ "$STATE" != "Booted" ]]; then
  echo "==> Booting simulator..."
  xcrun simctl boot "$UDID"
  xcrun simctl bootstatus "$UDID" -b
fi

xcrun simctl terminate "$UDID" "$BUNDLE_ID" >/dev/null 2>&1 || true
echo "==> Installing $APP_PATH"
xcrun simctl install "$UDID" "$APP_PATH"

DATA_CONTAINER="$(xcrun simctl get_app_container "$UDID" "$BUNDLE_ID" data)"
DOCS_DIR="$DATA_CONTAINER/Documents"
mkdir -p "$DOCS_DIR"

if [[ "$RESET_SAVES" -eq 1 ]]; then
  rm -f "$DOCS_DIR/memcard_a.raw" "$DOCS_DIR/memcard_b.raw" "$DOCS_DIR/log.txt"
fi

if [[ -n "$ISO_COPY" ]]; then
  if [[ ! -f "$ISO_COPY" ]]; then
    echo "error: disc image not found at: $ISO_COPY" >&2
    exit 1
  fi
  EXT="${ISO_COPY##*.}"
  cp -f "$ISO_COPY" "$DOCS_DIR/game.$EXT"
  echo "==> Copied disc image into $DOCS_DIR/game.$EXT"
fi

if [[ -n "$GCN_INPUT_SPEC" ]]; then
  SIMCTL_CHILD_GCN_INPUT="$GCN_INPUT_SPEC" xcrun simctl launch "$UDID" "$BUNDLE_ID"
else
  xcrun simctl launch "$UDID" "$BUNDLE_ID"
fi
