#!/bin/bash
# Google Colab cross-compilation script for LMMS (Windows x64)
# Usage: bash build_colab.sh

set -e

# 1. Install build tools and switch MinGW to POSIX threads (critical for std::thread)
apt-get update && apt-get install -y \
    cmake ninja-build ccache mingw-w64 \
    qtbase5-dev qttools5-dev zip unzip curl tar pkg-config git

update-alternatives --set x86_64-w64-mingw32-g++ /usr/bin/x86_64-w64-mingw32-g++-posix
update-alternatives --set x86_64-w64-mingw32-gcc /usr/bin/x86_64-w64-mingw32-gcc-posix
update-alternatives --set i686-w64-mingw32-g++ /usr/bin/i686-w64-mingw32-g++-posix
update-alternatives --set i686-w64-mingw32-gcc /usr/bin/i686-w64-mingw32-gcc-posix

# 2. Set up vcpkg + persistent binary cache on Google Drive
export VCPKG_ROOT=/content/vcpkg
export VCPKG_DEFAULT_BINARY_CACHE=/content/drive/MyDrive/lmms_vcpkg_cache
export CCACHE_DIR=/content/drive/MyDrive/lmms_ccache
mkdir -p "$VCPKG_DEFAULT_BINARY_CACHE" "$CCACHE_DIR"

if [ ! -d "$VCPKG_ROOT" ]; then
    git clone https://github.com/microsoft/vcpkg "$VCPKG_ROOT"
    "$VCPKG_ROOT/bootstrap-vcpkg.sh" -disableMetrics
fi

# 3. Configure and build in Colab's fast local /content/ drive (not directly on slow Drive I/O)
cp -r /content/drive/MyDrive/lmms_fork /content/lmms_build_src
cd /content/lmms_build_src

cmake -B build-win64 -G Ninja \
  -DCMAKE_TOOLCHAIN_FILE=cmake/toolchains/x64-mingw-vcpkg.cmake \
  -DCMAKE_CXX_COMPILER_LAUNCHER=ccache \
  -DWANT_ALSA=OFF -DWANT_PULSEAUDIO=OFF -DWANT_JACK=OFF -DWANT_SNDIO=OFF -DWANT_SDL=OFF

cmake --build build-win64 -j $(nproc)

# 4. Package portable Windows folder back to Google Drive
cmake --install build-win64 --prefix /content/lmms_win64_out
cd /content/lmms_win64_out && zip -r /content/drive/MyDrive/lmms_custom_build.zip .
echo "Build complete! Output: /content/drive/MyDrive/lmms_custom_build.zip"
