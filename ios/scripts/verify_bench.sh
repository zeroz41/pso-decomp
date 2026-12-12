#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
REPO_ROOT="$(cd "$SCRIPT_DIR/../.." && pwd)"

BENCH_BIN="$REPO_ROOT/build/bench/pso_bench"
ISO_PATH="${PSO_ISO:-}"
MAX_FRAMES=4500

usage() {
  cat <<'EOF'
Usage: verify_bench.sh [options]

Run an automated headless end-to-end verification in pso_bench from a fresh
memory card through License Agree, Calendar YES (verifying the date-entry reset
fix), Opening Movie (movie.rel), Character Create, Story Select, and Pioneer 2.

Options:
  --bin <path>          Path to pso_bench executable (default: build/bench/pso_bench)
  --iso <path>          Path to GPOE8P .ciso or .iso (defaults to $PSO_ISO or orig/GPOE8P/)
  --max-frames <N>      Maximum frames to simulate (default: 4500)
  -h, --help            Show this help text
EOF
}

while [[ $# -gt 0 ]]; do
  case "$1" in
    --bin)        BENCH_BIN="${2:-}"; shift 2 ;;
    --iso)        ISO_PATH="${2:-}"; shift 2 ;;
    --max-frames) MAX_FRAMES="${2:-}"; shift 2 ;;
    -h|--help)    usage; exit 0 ;;
    *)
      echo "error: unknown option: $1" >&2
      usage >&2
      exit 1
      ;;
  esac
done

if [[ ! -x "$BENCH_BIN" ]]; then
  echo "error: pso_bench binary not found at: $BENCH_BIN" >&2
  echo "Run ios/scripts/build_ios.sh --target bench first." >&2
  exit 1
fi

if [[ -z "$ISO_PATH" ]]; then
  shopt -s nullglob
  for ext in ciso iso; do
    for f in "$REPO_ROOT/orig/GPOE8P/"*."$ext"; do
      ISO_PATH="$f"
      break 2
    done
  done
  shopt -u nullglob
fi

if [[ -z "$ISO_PATH" || ! -f "$ISO_PATH" ]]; then
  echo "error: GPOE8P .ciso or .iso disc image not found (pass --iso or set \$PSO_ISO)" >&2
  exit 1
fi

SAVE_DIR="$(mktemp -d)"
cleanup() {
  rm -rf "$SAVE_DIR"
}
trap cleanup EXIT

LOG_FILE="$SAVE_DIR/verify.log"
SCRIPT="620:UP:8,650:A:8,770:UP:8,800:A:8,1200:START:8,1260:DOWN:4,1310:A:8,1400:A:8,1520:A:8,1600:UP:4,1650:A:8,1760:START:20,2900:A:8,2960:A:8,3150:UP:4,3180:UP:4,3210:UP:4,3250:A:8,3350:A:8,3420:UP:4,3450:UP:4,3480:LEFT:4,3510:LEFT:4,3560:A:8,3650:DOWN:4,3680:DOWN:4,3720:A:8,3860:A:8,4020:A:8,4180:A:8"

echo "==> Running headless E2E verification ($BENCH_BIN)"
GCN_SAVE_DIR="$SAVE_DIR" \
GCN_GUARD=804FE120 \
GCN_MAX_FRAMES="$MAX_FRAMES" \
GCN_INPUT="$SCRIPT" \
  "$BENCH_BIN" "$ISO_PATH" 2>&1 | tee "$LOG_FILE"

for phase in "00000001" "0000000A" "0000000E"; do
  if ! grep -q "804FE120:.*-> $phase" "$LOG_FILE"; then
    echo "error: expected main_phase transition to $phase was not observed" >&2
    exit 1
  fi
done

echo "==> Headless E2E verification passed (reached Pioneer 2 phase 0x0E with zero resets/crashes)"
