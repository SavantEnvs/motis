#!/usr/bin/env bash
# mayhem/build.sh — motis: sanitized motislib + libFuzzer harnesses (+ -standalone reproducers) and
# upstream gtest files for the fuzzed sources (motis-fuzz-test), all in one CMake tree (build-mayhem/, gitignored by /*build*).
set -euo pipefail
[ -n "${SOURCE_DATE_EPOCH:-}" ] || unset SOURCE_DATE_EPOCH
: "${SANITIZER_FLAGS=-fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer}"
: "${DEBUG_FLAGS:=-g -gdwarf-3}"
: "${CC:=clang}" ; : "${CXX:=clang++}" ; : "${LIB_FUZZING_ENGINE:=-fsanitize=fuzzer}"
: "${STANDALONE_FUZZ_MAIN:=/opt/mayhem/StandaloneFuzzTargetMain.c}"
: "${MAYHEM_JOBS:=$(nproc)}"
: "${COVERAGE_FLAGS=}"
export CC CXX
cd "$SRC"

# Dependencies: motis' pkg closure, pre-fetched into the image (Dockerfile). ./deps is gitignored
# upstream, so a `git clean -ffdX` removes it and this re-creates it from the read-only cache.
DEPS=/opt/toolchains/deps/motis-pkg-deps/src
if [ ! -f deps/CMakeLists.txt ]; then
  rm -rf deps
  cp -a "$DEPS" deps
  chmod -R u+w deps
fi

# mayhem/lsan_off.cc (__lsan_is_turned_off) is linked into every fuzz, -standalone and test binary.
HARNESSES="fuzz_gbfs;fuzz_fasta;fuzz_siri_fm;fuzz_elevator_osm_mapping;fuzz_config;fuzz_parse_location;fuzz_itinerary_id"
# Dependencies: -O1 + line tables (DWARF 3) only; motis' own code gets the full flags via fuzz.cmake.
# NO_BUILDCACHE: upstream cmake/buildcache.cmake would download a compiler launcher (network).
cmake -S . -B build-mayhem -G Ninja \
  --compile-no-warning-as-error \
  -DNO_BUILDCACHE=ON \
  -DCMAKE_BUILD_TYPE=None \
  -DCMAKE_C_FLAGS="-O1 -gline-tables-only -gdwarf-3 $COVERAGE_FLAGS" \
  -DCMAKE_CXX_FLAGS="-O1 -gline-tables-only -gdwarf-3 $COVERAGE_FLAGS" \
  -DCMAKE_PROJECT_motis_INCLUDE="$SRC/mayhem/fuzz.cmake" \
  -DMAYHEM_SANITIZER_FLAGS="$SANITIZER_FLAGS" \
  -DMAYHEM_DEBUG_FLAGS="$DEBUG_FLAGS" \
  -DMAYHEM_FUZZING_ENGINE="$LIB_FUZZING_ENGINE" \
  -DMAYHEM_STANDALONE_MAIN="$STANDALONE_FUZZ_MAIN" \
  -DMAYHEM_HARNESSES="$HARNESSES" \
  -DMAYHEM_LSAN_OFF="$SRC/mayhem/lsan_off.cc" \
  -DMAYHEM_OUT_DIR="$SRC/build-mayhem/fuzz"

targets=(motis-fuzz-test)
IFS=';' read -ra hs <<< "$HARNESSES"
for h in "${hs[@]}"; do targets+=("$h" "$h-standalone"); done
cmake --build build-mayhem -j"$MAYHEM_JOBS" --target "${targets[@]}"

# Install the fuzz binaries at /mayhem/<target> (the paths the Mayhemfiles name).
for h in "${hs[@]}"; do
  cp -f "build-mayhem/fuzz/$h" "/mayhem/$h"
  cp -f "build-mayhem/fuzz/$h-standalone" "/mayhem/$h-standalone"
done
