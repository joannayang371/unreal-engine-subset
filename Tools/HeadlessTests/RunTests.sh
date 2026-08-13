#!/usr/bin/env bash
# Copyright Epic Games, Inc. All Rights Reserved.
#
# Builds and runs the headless automation tests. See README.md.

set -euo pipefail

HARNESS_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
REPO_ROOT="$(cd "${HARNESS_DIR}/../.." && pwd)"
BUILD_DIR="${HARNESS_DIR}/Build"
CXX="${CXX:-g++}"

# Test files, paired with the module include path they need.
SOURCES=(
	"${HARNESS_DIR}/Main.cpp"
	"${REPO_ROOT}/Engine/Source/Runtime/AudioMixerCore/Tests/AudioMixerChannelTests.cpp"
)

INCLUDES=(
	"-I${HARNESS_DIR}/Shim"
	"-I${REPO_ROOT}/Engine/Source/Runtime/AudioMixerCore/Public"
)

mkdir -p "${BUILD_DIR}"

echo "Building headless automation tests with ${CXX}..."
"${CXX}" \
	-std=c++17 \
	-Wall \
	-Wextra \
	-Werror \
	-Wno-unused-parameter \
	-DWITH_DEV_AUTOMATION_TESTS=1 \
	"${INCLUDES[@]}" \
	"${SOURCES[@]}" \
	-o "${BUILD_DIR}/HeadlessTests"

echo "Running headless automation tests..."
"${BUILD_DIR}/HeadlessTests" "$@"
