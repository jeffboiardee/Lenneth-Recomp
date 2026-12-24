#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
REPO_ROOT="$(cd "$ROOT/.." && pwd)"
BUILD_DIR="$ROOT/build/macos-arm64"
OUTPUT_DIR="$ROOT/dist_macos_arm64"
BINARY_PATH="$OUTPUT_DIR/valkyrie_recomp"
ASSET_SOURCE="$REPO_ROOT/extracted/assets"

if [[ "$(uname -s)" != "Darwin" ]]; then
  echo "This build-and-dry-run script only runs on macOS." >&2
  echo "Current host: $(uname -s) $(uname -m)" >&2
  echo "The generated Apple Silicon artifact is already staged at: $BINARY_PATH" >&2
  exit 2
fi

if [[ "$(uname -m)" != "arm64" ]]; then
  echo "This build-and-dry-run script requires Apple Silicon (arm64)." >&2
  echo "Current host architecture: $(uname -m)" >&2
  exit 3
fi

mkdir -p "$OUTPUT_DIR"

cmake --preset macos-arm64 -S "$ROOT" >/dev/null
cmake --build --preset macos-arm64 --parallel >/dev/null

cp "$BUILD_DIR/valkyrie_recomp" "$BINARY_PATH"
chmod +x "$BINARY_PATH"

if [[ -d "$ASSET_SOURCE" ]]; then
  rm -rf "$OUTPUT_DIR/assets"
  cp -a "$ASSET_SOURCE" "$OUTPUT_DIR/assets"
fi

cat > "$OUTPUT_DIR/README.txt" <<EOF
Valkyrie Profile native runtime scaffold (macOS arm64)

This distribution was built on Apple Silicon macOS and is intended for dry-run validation of the native runtime scaffold.

Notes:
- This is not a complete packaged game; it is a validation bundle for the recovered runtime and asset-root flow.
- The binary expects the copied asset tree at ./assets.
- Run this binary in a macOS arm64 GUI session to validate the native runtime bootstrap and scene flow.
EOF

echo "Built and staged macOS arm64 runtime at: $BINARY_PATH"
echo "Starting dry run..."
exec "$BINARY_PATH"
