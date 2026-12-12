#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
REPO_ROOT="$(cd "$SCRIPT_DIR/../.." && pwd)"

TARGET="sim"
ISO_PATH="${PSO_ISO:-}"
BUNDLE_ISO="ON"
TEAM_ID=""
BUNDLE_ID="com.psodecomp.psoios"
CONFIG="RelWithDebInfo"
BUILD_DIR=""
CLEAN=0

usage() {
  cat <<'EOF'
Usage: build_ios.sh [options]

Build the native iOS Metal app, device IPA/app, or headless benchmark for
Phantasy Star Online Episode I & II Plus (GPOE8P).

You must supply your own GPOE8P .iso or .ciso disc image (never committed).

Options:
  --target <sim|device|bench|all>   Build target (default: sim)
  --iso <path>                      Path to GPOE8P .iso or .ciso image
                                    (defaults to $PSO_ISO or orig/GPOE8P/*.{ciso,iso})
  --bundle-iso                      Embed disc image inside pso_ios.app (default)
  --no-bundle-iso                   Build thin app without embedding disc image
  --team <TEAM_ID>                  Apple Developer Team ID for automatic device signing
  --bundle-id <ID>                  Bundle identifier (default: com.psodecomp.psoios)
  --config <RelWithDebInfo|Release|Debug>
                                    CMake/Xcode configuration (default: RelWithDebInfo)
  --build-dir <dir>                 Override build directory (single target only)
  --clean                           Remove target build directory before configuring
  -h, --help                        Show this help text
EOF
}

abspath() {
  python3 -c 'import os, sys; print(os.path.abspath(sys.argv[1]))' "$1"
}

resolve_iso() {
  if [[ -n "$ISO_PATH" ]]; then
    if [[ ! -f "$ISO_PATH" ]]; then
      echo "error: disc image not found at: $ISO_PATH" >&2
      exit 1
    fi
    abspath "$ISO_PATH"
    return
  fi

  local candidate=""
  shopt -s nullglob
  for ext in ciso iso; do
    for f in "$REPO_ROOT/orig/GPOE8P/"*."$ext"; do
      candidate="$f"
      break 2
    done
  done
  shopt -u nullglob

  if [[ -z "$candidate" ]]; then
    cat >&2 <<'EOF'
error: no GPOE8P .ciso or .iso disc image found.
Provide one via:
  1. --iso /path/to/GPOE8P.ciso
  2. PSO_ISO=/path/to/GPOE8P.ciso
  3. Placing a GPOE8P .ciso or .iso inside orig/GPOE8P/ (gitignored)
EOF
    exit 1
  fi
  abspath "$candidate"
}

while [[ $# -gt 0 ]]; do
  case "$1" in
    --target)      TARGET="${2:-}"; shift 2 ;;
    --iso)         ISO_PATH="${2:-}"; shift 2 ;;
    --bundle-iso)  BUNDLE_ISO="ON"; shift ;;
    --no-bundle-iso) BUNDLE_ISO="OFF"; shift ;;
    --team)        TEAM_ID="${2:-}"; shift 2 ;;
    --bundle-id)   BUNDLE_ID="${2:-}"; shift 2 ;;
    --config)      CONFIG="${2:-}"; shift 2 ;;
    --build-dir)   BUILD_DIR="${2:-}"; shift 2 ;;
    --clean)       CLEAN=1; shift ;;
    -h|--help)     usage; exit 0 ;;
    *)
      echo "error: unknown option: $1" >&2
      usage >&2
      exit 1
      ;;
  esac
done

case "$TARGET" in
  sim|device|bench|all) ;;
  *)
    echo "error: invalid --target '$TARGET' (expected sim, device, bench, or all)" >&2
    exit 1
    ;;
esac

if [[ "$TARGET" == "all" && -n "$BUILD_DIR" ]]; then
  echo "error: --build-dir cannot be used with --target all" >&2
  exit 1
fi

GAME_ISO="$(resolve_iso)"
echo "==> Using disc image: $GAME_ISO"

build_apple_ios() {
  local kind="$1" # sim | device
  local sysroot="$2"
  local dir="${BUILD_DIR:-$REPO_ROOT/build/ios-$kind}"

  if [[ "$CLEAN" -eq 1 && -d "$dir" ]]; then
    echo "==> Cleaning $dir"
    rm -rf "$dir"
  fi

  local cmake_args=(
    -S "$REPO_ROOT/ios"
    -B "$dir"
    -G Xcode
    -DCMAKE_SYSTEM_NAME=iOS
    "-DCMAKE_OSX_SYSROOT=$sysroot"
    -DCMAKE_OSX_ARCHITECTURES=arm64
    "-DGAME_ISO=$GAME_ISO"
    "-DPSO_BUNDLE_ISO=$BUNDLE_ISO"
    "-DPSO_BUNDLE_ID=$BUNDLE_ID"
  )
  if [[ -n "$TEAM_ID" ]]; then
    cmake_args+=("-DPSO_DEVELOPMENT_TEAM=$TEAM_ID")
  fi

  echo "==> Configuring iOS ($kind) in $dir"
  cmake "${cmake_args[@]}"

  local build_args=(
    --build "$dir"
    --config "$CONFIG"
    --target pso_ios
  )
  if [[ "$kind" == "device" ]]; then
    if [[ -n "$TEAM_ID" ]]; then
      build_args+=(-- -allowProvisioningUpdates)
    else
      echo "note: --team not provided; building device target unsigned (CODE_SIGNING_ALLOWED=NO)"
      build_args+=(-- CODE_SIGNING_ALLOWED=NO)
    fi
  fi

  echo "==> Building pso_ios ($kind, $CONFIG)"
  cmake "${build_args[@]}"

  local app_path="$dir/${CONFIG}-${sysroot}/pso_ios.app"
  echo "==> Built: $app_path"
}

build_bench() {
  local dir="${BUILD_DIR:-$REPO_ROOT/build/bench}"
  if [[ "$CLEAN" -eq 1 && -d "$dir" ]]; then
    echo "==> Cleaning $dir"
    rm -rf "$dir"
  fi

  local gen_args=()
  if command -v ninja >/dev/null 2>&1; then
    gen_args=(-G Ninja)
  fi

  echo "==> Configuring headless bench in $dir"
  cmake -S "$REPO_ROOT/ios" -B "$dir" "${gen_args[@]}" \
    "-DCMAKE_BUILD_TYPE=$CONFIG" \
    -DGCN_BENCH_ONLY=ON \
    "-DGAME_ISO=$GAME_ISO"

  echo "==> Building pso_bench"
  cmake --build "$dir" --target pso_bench
  echo "==> Built: $dir/pso_bench"
}

case "$TARGET" in
  sim)    build_apple_ios sim iphonesimulator ;;
  device) build_apple_ios device iphoneos ;;
  bench)  build_bench ;;
  all)
    build_bench
    build_apple_ios sim iphonesimulator
    ;;
esac
