# embedded-tools

Build and test tooling shared by the C libraries `pl`, `serial` and `modbus`: the
cross-compile toolchain files, and the support code and runners that let a library's
host tests run unchanged on a microcontroller.

## Layout

```
cmake/toolchains/   compile for a target: arm-none-eabi-cortex-m4, avr-atmega128a
cmake/targets/      build and run tests on a target: toolchain, support code, runner
targets/<target>/   support code linked into every test program for that target
```

## Use

A library takes this repository as a git submodule (`external/embedded-tools`) and points a CMake
preset at a file in `cmake/toolchains/` (compile only) or `cmake/targets/` (build and run the
tests). A target file sets `CMAKE_CROSSCOMPILING_EMULATOR`, so `ctest` runs each test program
on the target and reads its exit status, and it defines the target `tools::test_support`,
which the library's test helper links into every test program when it exists.

## Licence

MIT (`LICENSE`).

Parts of this repository are written with Claude Code, under the author's
direction and review.
