#!/bin/sh
set -eu
ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
NDK="${ANDROID_NDK:-$HOME/Library/Android/sdk/ndk/29.0.14206865}"
ABI="${ANDROID_ABI:-arm64-v8a}"
BUILD="$ROOT/../build/daemon-$ABI"
if [ ! -f "$NDK/build/cmake/android.toolchain.cmake" ]; then
  echo "Android NDK not found: $NDK" >&2
  exit 1
fi
cmake -S "$ROOT/daemon" -B "$BUILD" -G Ninja \
  -DANDROID_ABI="$ABI" \
  -DANDROID_PLATFORM=android-21 \
  -DCMAKE_BUILD_TYPE=MinSizeRel \
  -DCMAKE_TOOLCHAIN_FILE="$NDK/build/cmake/android.toolchain.cmake"
cmake --build "$BUILD"
