#!/usr/bin/env bash
#
# mayhem/build.sh — build OpenEnroth's fuzz harnesses and its unit-test suite.
#
# Runs in the commit image as `mayhem` in /mayhem. Upstream's own CMake build is configured twice, out of
# tree, in gitignored build-* directories (upstream's .gitignore covers build-*):
#   build-fuzz  ASan+UBSan+SanCov ($SANITIZER_FLAGS, -fsanitize=fuzzer-no-link, $DEBUG_FLAGS) — the
#               upstream libraries plus the harnesses in mayhem/fuzz/, injected with
#               CMAKE_PROJECT_OpenEnroth_INCLUDE so no upstream file is edited.
#   build-test  upstream's normal Release flags — OpenEnroth_UnitTest (gtest), which mayhem/test.sh runs.
# Air-gapped: submodules come with the checkout, system libraries from apt, and the ztd.text FetchContent
# deps from /opt/toolchains/deps (pre-fetched by the Dockerfile); cpptrace uses apt's libdwarf.
set -euo pipefail
[ -n "${SOURCE_DATE_EPOCH:-}" ] || unset SOURCE_DATE_EPOCH

: "${SANITIZER_FLAGS=-fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer}"
: "${DEBUG_FLAGS:=-g -gdwarf-3}"
: "${CC:=clang}" ; : "${CXX:=clang++}" ; : "${LIB_FUZZING_ENGINE:=-fsanitize=fuzzer}"
: "${STANDALONE_FUZZ_MAIN:=/opt/mayhem/StandaloneFuzzTargetMain.c}"
: "${MAYHEM_JOBS:=$(nproc)}"
: "${COVERAGE_FLAGS=}"
: "${OE_ZTD_DEPS:=/opt/toolchains/deps/ztd}"
export SANITIZER_FLAGS DEBUG_FLAGS CC CXX LIB_FUZZING_ENGINE STANDALONE_FUZZ_MAIN MAYHEM_JOBS COVERAGE_FLAGS

cd "$SRC"

common_args=(
  -S "$SRC"
  -DOE_USE_PREBUILT_DEPENDENCIES=OFF
  -DOE_CHECK_STYLE=OFF -DOE_CHECK_LUA_STYLE=OFF -DOE_CHECK_TIDY=OFF
  -DOE_USE_CCACHE=OFF -DOE_USE_SCCACHE=OFF -DOE_USE_LD_MOLD=OFF
  -DCPPTRACE_USE_EXTERNAL_LIBDWARF=ON -DCPPTRACE_FIND_LIBDWARF_WITH_PKGCONFIG=ON
  -DFETCHCONTENT_FULLY_DISCONNECTED=ON
)
for dep in cmake idk inline_containers encoding_tables cuneicode platform; do
  up="$(echo "$dep" | tr '[:lower:]' '[:upper:]')"
  common_args+=("-DFETCHCONTENT_SOURCE_DIR_ZTD.${up}=${OE_ZTD_DEPS}/${dep}")
done

# LeakSanitizer is turned off for every fuzz and -standalone binary by mayhem/lsan_off.cc, which
# mayhem/fuzz/targets.cmake compiles (with the sanitized flags below) into each harness executable.
test -f "$SRC/mayhem/lsan_off.cc"

# 1+2) Sanitized, coverage-instrumented upstream libraries + harnesses (fuzzer and -standalone binaries).
fuzz_flags="$SANITIZER_FLAGS -fsanitize=fuzzer-no-link $DEBUG_FLAGS"
cmake -B build-fuzz "${common_args[@]}" \
  -DCMAKE_BUILD_TYPE=Debug -DOE_BUILD_TESTS=OFF -DOE_BUILD_TOOLS=OFF \
  -DCMAKE_C_FLAGS="$fuzz_flags" -DCMAKE_CXX_FLAGS="$fuzz_flags" \
  -DCMAKE_C_FLAGS_DEBUG="-O1 $DEBUG_FLAGS" -DCMAKE_CXX_FLAGS_DEBUG="-O1 $DEBUG_FLAGS" \
  -DOE_MAYHEM_FUZZ_DIR="$SRC/mayhem/fuzz" -DCMAKE_PROJECT_OpenEnroth_INCLUDE="$SRC/mayhem/fuzz/inject.cmake"
cmake --build build-fuzz -j"$MAYHEM_JOBS" --target oe_fuzz

# Fuzzers stay in build-fuzz/ (the Mayhemfiles point there); reproducers are copied to /mayhem.
for f in "$SRC"/mayhem/fuzz/fuzz_*.cpp; do
  name="$(basename "$f" .cpp)"
  test -x "build-fuzz/$name"
  install -m 0755 "build-fuzz/$name-standalone" "$SRC/$name-standalone"
done

# 3) Upstream's unit-test suite with its normal flags (independent of the sanitized build).
cmake -B build-test "${common_args[@]}" \
  -DCMAKE_BUILD_TYPE=Release -DOE_BUILD_TESTS=ON -DOE_BUILD_TOOLS=ON \
  -DCMAKE_C_FLAGS="$COVERAGE_FLAGS" -DCMAKE_CXX_FLAGS="$COVERAGE_FLAGS"
cmake --build build-test -j"$MAYHEM_JOBS" --target OpenEnroth_UnitTest LodTool
