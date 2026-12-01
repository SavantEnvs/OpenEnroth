#!/usr/bin/env bash
#
# mayhem/test.sh — run OpenEnroth's own gtest unit suite (OpenEnroth_UnitTest, built by mayhem/build.sh
# with upstream's normal Release flags into build-test/) and report CTRF counts. The suite asserts values
# (LOD/SND/VID/PCX/PNG round-trips, config, serialization, streams, ...), so a neutered binary fails it.
#
# Excluded: StackTrace.NullFunctionCallIsTraced — a death test that expects symbolized frames in the trace,
# which a Release build without debug info cannot produce (it fails on pristine upstream in this image too).
set -uo pipefail
[ -n "${SOURCE_DATE_EPOCH:-}" ] || unset SOURCE_DATE_EPOCH
: "${MAYHEM_JOBS:=$(nproc)}"
cd "$SRC"

emit_ctrf() {
  local tool="$1" passed="$2" failed="$3" skipped="${4:-0}" pending="${5:-0}" other="${6:-0}"
  local tests=$(( passed + failed + skipped + pending + other ))
  cat > "${CTRF_REPORT:-$SRC/ctrf-report.json}" <<JSON
{
  "results": {
    "tool": { "name": "$tool" },
    "summary": {
      "tests": $tests,
      "passed": $passed,
      "failed": $failed,
      "pending": $pending,
      "skipped": $skipped,
      "other": $other
    }
  }
}
JSON
  printf 'CTRF {"results":{"tool":{"name":"%s"},"summary":{"tests":%d,"passed":%d,"failed":%d,"pending":%d,"skipped":%d,"other":%d}}}\n' \
    "$tool" "$tests" "$passed" "$failed" "$pending" "$skipped" "$other"
  [ "$failed" -eq 0 ]
}

runner="$SRC/build-test/test/Bin/UnitTest/OpenEnroth_UnitTest"
if [ ! -x "$runner" ]; then
  echo "test.sh: $runner missing — mayhem/build.sh did not build the unit suite" >&2
  emit_ctrf gtest 0 1
  exit 1
fi

log="$(mktemp)"
(cd "$(dirname "$runner")" && "$runner" --gtest_filter='-StackTrace.NullFunctionCallIsTraced' --gtest_color=no) >"$log" 2>&1
rc=$?
tail -n 30 "$log"

ran="$(sed -nE 's/^\[==========\] ([0-9]+) tests? from .* ran\..*/\1/p' "$log" | tail -1)"
passed="$(sed -nE 's/^\[  PASSED  \] ([0-9]+) tests?\..*/\1/p' "$log" | tail -1)"
failed="$(sed -nE 's/^\[  FAILED  \] ([0-9]+) tests?, listed below.*/\1/p' "$log" | tail -1)"
skipped="$(sed -nE 's/^\[  SKIPPED \] ([0-9]+) tests?, listed below.*/\1/p' "$log" | tail -1)"
rm -f "$log"
: "${passed:=0}" "${failed:=0}" "${skipped:=0}"

# No gtest summary (or a non-zero exit without counted failures) means the suite did not really run.
if [ -z "$ran" ] || [ "$ran" -eq 0 ] || { [ "$rc" -ne 0 ] && [ "$failed" -eq 0 ]; }; then
  failed=$(( failed + 1 ))
fi
emit_ctrf gtest "$passed" "$failed" "$skipped"
