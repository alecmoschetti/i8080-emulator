#!/usr/bin/env bash
# =============================================================================
# build.sh — Bootstrap and build script for the i8080 Space Invaders Emulator
#
# Supported platforms:
#   Linux   — apt-get (Debian/Ubuntu)
#   macOS   — Homebrew (brew)
#   Windows — MSYS2/MinGW (pacman) with vcpkg fallback for SDL2_mixer
#
# Usage:
#   ./build.sh [OPTIONS]
#
# Options:
#   --debug         Build with the debug preset (default: release)
#   --run           Run the emulator after a successful build
#   --test          Run the CTest suite after a successful build
#   --rom PATH      Path to the Space Invaders ROM directory (required for --run)
#   --help          Show this message
#
# Examples:
#   ./build.sh
#   ./build.sh --debug --test
#   ./build.sh --run --rom ./roms
# =============================================================================

set -euo pipefail

# -----------------------------------------------------------------------------
# Argument parsing
# -----------------------------------------------------------------------------
BUILD_TYPE="release"
RUN_AFTER=false
RUN_TESTS=false
ROM_PATH=""

while [[ $# -gt 0 ]]; do
	case "$1" in
	--debug)
		BUILD_TYPE="debug"
		shift
		;;
	--run)
		RUN_AFTER=true
		shift
		;;
	--test)
		RUN_TESTS=true
		shift
		;;
	--rom)
		ROM_PATH="$2"
		shift 2
		;;
	--help)
		sed -n '/^# Usage/,/^# =====/p' "$0" | grep '^#' | sed 's/^# \?//'
		exit 0
		;;
	*)
		echo "Unknown option: $1"
		echo "Run ./build.sh --help for usage."
		exit 1
		;;
	esac
done

# -----------------------------------------------------------------------------
# Helpers
# -----------------------------------------------------------------------------
info() { printf '\033[1;34m[INFO]\033[0m  %s\n' "$*"; }
success() { printf '\033[1;32m[OK]\033[0m    %s\n' "$*"; }
warn() { printf '\033[1;33m[WARN]\033[0m  %s\n' "$*"; }
die() {
	printf '\033[1;31m[ERROR]\033[0m %s\n' "$*" >&2
	exit 1
}

require_cmd() {
	command -v "$1" &>/dev/null || die "'$1' not found. $2"
}

# -----------------------------------------------------------------------------
# Platform detection
# -----------------------------------------------------------------------------
detect_platform() {
	case "$(uname -s)" in
	Linux*) echo "linux" ;;
	Darwin*) echo "mac" ;;
	MINGW* | MSYS* | CYGWIN*) echo "windows" ;;
	*) die "Unsupported platform: $(uname -s)" ;;
	esac
}

PLATFORM=$(detect_platform)
PRESET="${PLATFORM}-${BUILD_TYPE}"
BUILD_DIR="build/${PRESET}"

info "Platform : ${PLATFORM}"
info "Preset   : ${PRESET}"
info "Build dir: ${BUILD_DIR}"

# -----------------------------------------------------------------------------
# Dependency installation
# -----------------------------------------------------------------------------
install_deps_linux() {
	info "Installing dependencies via apt-get..."
	if ! dpkg -s libsdl2-dev libsdl2-mixer-dev cmake gcc &>/dev/null 2>&1; then
		sudo apt-get update -qq
		sudo apt-get install -y \
			cmake \
			gcc \
			libsdl2-dev \
			libsdl2-mixer-dev \
			clang-tidy
	else
		success "Dependencies already installed."
	fi
}

install_deps_mac() {
	require_cmd brew \
		"Homebrew is required. Install it from https://brew.sh"

	info "Installing dependencies via Homebrew..."
	# brew install is idempotent — safe to run if already installed
	brew install llvm cmake sdl2 sdl2_mixer
	success "Homebrew dependencies installed."
}

install_deps_windows() {
	require_cmd pacman \
		"This script targets MSYS2/MinGW. Install MSYS2 from https://www.msys2.org"

	info "Installing dependencies via pacman (MSYS2)..."
	pacman -S --needed --noconfirm \
		mingw-w64-x86_64-cmake \
		mingw-w64-x86_64-ninja \
		mingw-w64-x86_64-clang \
		mingw-w64-x86_64-clang-tools-extra \
		mingw-w64-x86_64-SDL2 \
		mingw-w64-x86_64-SDL2_mixer
	success "MSYS2 dependencies installed."
}

case "${PLATFORM}" in
linux) install_deps_linux ;;
mac) install_deps_mac ;;
windows) install_deps_windows ;;
esac

# -----------------------------------------------------------------------------
# Git submodules
# -----------------------------------------------------------------------------
require_cmd git "Git is required to initialize submodules"

info "Initializing git submodules..."
git submodule update --init --recursive
success "submodules initialized"

# -----------------------------------------------------------------------------
# CMake configure + build
#
# NOTE: The win-debug preset contains a hardcoded vcpkg toolchain path tied
# to a specific developer machine. On Windows, we bypass the preset's
# CMAKE_TOOLCHAIN_FILE and let MSYS2's pacman-installed SDL2/SDL2_mixer be
# found natively by CMake's find_package. If you need vcpkg, set
# VCPKG_ROOT in your environment before running this script.
# -----------------------------------------------------------------------------
require_cmd cmake "CMake is required. See https://cmake.org/download"

info "Configuring with preset '${PRESET}'..."

if [[ "${PLATFORM}" == "windows" ]]; then
	# Override the hardcoded toolchain path from the win-debug/win-release preset.
	# If VCPKG_ROOT is set, honour it; otherwise let CMake find packages natively
	# via the MSYS2 sysroot (which pacman populated above).
	TOOLCHAIN_ARG=""
	if [[ -n "${VCPKG_ROOT:-}" ]]; then
		TOOLCHAIN_ARG="-DCMAKE_TOOLCHAIN_FILE=${VCPKG_ROOT}/scripts/buildsystems/vcpkg.cmake"
		info "Using vcpkg toolchain from VCPKG_ROOT: ${VCPKG_ROOT}"
	else
		warn "VCPKG_ROOT not set — relying on MSYS2 packages for SDL2/SDL2_mixer."
		# Explicitly clear the toolchain so cmake --preset doesn't try to read the
		# baked-in path that only exists on the original developer's machine.
		TOOLCHAIN_ARG="-DCMAKE_TOOLCHAIN_FILE="
	fi

	cmake --preset "${PRESET}" -B "${BUILD_DIR}" ${TOOLCHAIN_ARG}
else
	cmake --preset "${PRESET}" -B "${BUILD_DIR}"
fi

info "Building..."
cmake --build "${BUILD_DIR}"
success "Build complete: ${BUILD_DIR}/"

# -----------------------------------------------------------------------------
# Optional: run tests
# -----------------------------------------------------------------------------
if [[ "${RUN_TESTS}" == true ]]; then
	info "Running CTest suite..."
	ctest --test-dir "${BUILD_DIR}" --output-on-failure
	success "All tests passed."
fi

# -----------------------------------------------------------------------------
# Optional: launch the emulator
# -----------------------------------------------------------------------------
if [[ "${RUN_AFTER}" == true ]]; then
	[[ -z "${ROM_PATH}" ]] && die "--run requires --rom <path> to the ROM directory."
	[[ -f "${ROM_PATH}" ]] || die "ROM directory not found: ${ROM_PATH}"

	BINARY="${BUILD_DIR}/emulator"
	[[ "${PLATFORM}" == "windows" ]] && BINARY="${BINARY}.exe"
	[[ -x "${BINARY}" ]] || die "Emulator binary not found at ${BINARY}"

	info "Launching emulator with ROM path: ${ROM_PATH}"
	"${BINARY}" "${ROM_PATH}"
fi
