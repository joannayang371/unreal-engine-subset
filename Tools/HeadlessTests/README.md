# Headless automation test harness

Runs the engine automation tests in this repository without an engine build.

This repository is a read-only audio subset (see the root `README.md`): there is no UnrealBuildTool,
no `Core` module and no engine target, so the normal path for these tests —
`UnrealEditor-Cmd -ExecCmds="Automation RunTests ..."` — cannot be used here. This harness compiles
the test sources *unmodified* against a small stand-in for the handful of Core APIs they touch, so
the assertions that guard the code under test still run on every push.

## Usage

```sh
Tools/HeadlessTests/RunTests.sh                  # build and run everything
Tools/HeadlessTests/RunTests.sh --filter=Channel # run tests whose name contains "Channel"
CXX=clang++ Tools/HeadlessTests/RunTests.sh       # pick a compiler
```

Exit code is non-zero if any test fails. CI runs this via `.github/workflows/headless-tests.yml`.

## Layout

- `Main.cpp` — runner: executes every registered test, prints results, sets the exit code.
- `Shim/` — minimal stand-ins for the Core headers the tests include, mapped onto the C++ standard
  library: `HAL/Platform.h`, `Containers/UnrealString.h` (`FString`), `Containers/Array.h`
  (`TArray`), `Containers/Set.h` (`TSet`), `Misc/Optional.h` (`TOptional`),
  `UObject/NameTypes.h` (`FName`, case-insensitive comparison), and `Misc/AutomationTest.h`
  (`IMPLEMENT_SIMPLE_AUTOMATION_TEST`, `UTEST_*`, `AddError`).
- `RunTests.sh` — build + run. `SOURCES` and `INCLUDES` list the test files and the module include
  paths they need.

## Covered tests

| Module | Tests |
| --- | --- |
| `Engine/Source/Runtime/AudioMixerCore` | `Tests/AudioMixerChannelTests.cpp` |

## Adding tests

Write the tests as normal engine automation tests, inside `#if WITH_DEV_AUTOMATION_TESTS`, then add
the file to `SOURCES` in `RunTests.sh` (plus the module's `Public` directory to `INCLUDES`). If the
tests reach for a Core API the shim does not have yet, add it to `Shim/` — keeping the shim faithful
to the engine's semantics — rather than changing the test to avoid it. Code whose headers pull in
large parts of `Core`, `CoreUObject` or `Engine` is not a good fit for this harness.
