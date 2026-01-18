# TCC is fundamentally broken on ARM64 macOS

## Issue

`moon test --target native` crashes with SIGBUS when running CRuntime tests on ARM64 macOS.

**Root Cause**: TCC (Tiny C Compiler) used by MoonBit is fundamentally broken on ARM64 macOS. It cannot even correctly return exit codes from the simplest programs.

## Evidence: TCC Cannot Return Exit Codes

```bash
# Simplest possible C program
echo "int main() { return 123; }" > test.c

# clang: works correctly
clang test.c -o exit_clang && ./exit_clang; echo $?  # → 123

# tcc: broken - returns 0 instead of 123
~/.moon/bin/internal/tcc test.c -o exit_tcc && ./exit_tcc; echo $?  # → 0
```

This is not a CRuntime-specific issue or stdout-related issue. TCC's ARM64 code generation is broken at a fundamental level.

## Exact Conditions

| Test Type | stdout → terminal | stdout → file/devnull |
|-----------|-------------------|----------------------|
| MoonBit runtime tests | ✅ Pass | ✅ Pass |
| CRuntime tests | ✅ Pass | ❌ SIGBUS |

## Environment

- macOS ARM64 (Apple Silicon)
- MoonBit toolchain using internal TCC

## Reproduction

```bash
# Clone wasm5
git clone https://github.com/moonbitlang/wasm5
cd wasm5
moon build --target native --debug

# MoonBit runtime test (i32.wast, test 35) - WORKS with redirect
~/.moon/bin/internal/tcc @./_build/native/debug/test/test/test.blackbox_test.rspfile "reference_test.mbt:35-36" > /tmp/out.txt
echo $?  # 0

# CRuntime test (i32.wast, test 118) - SIGBUS with redirect
~/.moon/bin/internal/tcc @./_build/native/debug/test/test/test.blackbox_test.rspfile "reference_test.mbt:118-119" > /tmp/out.txt
echo $?  # 138 (SIGBUS)

# CRuntime test (i32.wast, test 118) - WORKS without redirect
~/.moon/bin/internal/tcc @./_build/native/debug/test/test/test.blackbox_test.rspfile "reference_test.mbt:118-119"
echo $?  # 0
```

## Why `moon test` Fails

`moon test` internally redirects stdout to capture test results, which triggers this issue for any test that uses CRuntime.

## Analysis

TCC's ARM64 code generation is broken at multiple levels:

1. **Cannot return exit codes**: `return 123;` in main returns 0 instead of 123
2. **SIGBUS on CRuntime + stdout redirect**: The original symptom that led to this investigation
3. **Printf produces no output**: Standard library I/O doesn't work

This is NOT specific to:
- CRuntime's threaded code
- `#include <stdio.h>`
- stdout/TTY interaction

The root cause is fundamental TCC ARM64 code generation bugs.

## Workaround

Compile the generated C files with clang/gcc manually instead of using `moon test --target native`.

## Related

- GitHub Issue: https://github.com/moonbitlang/moonbit-docs/issues/1114
