# TCC SIGBUS on ARM64 macOS - Reproduction

## Issue

`moon test --target native` crashes with SIGBUS when running CRuntime tests on ARM64 macOS.

The issue is specific to:
1. **CRuntime** code (threaded code execution with function pointers)
2. **stdout redirection** (when stdout is not a terminal)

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

- The SIGBUS occurs in TCC-compiled code, not during compilation
- Same code compiled with clang works correctly
- The issue is specific to CRuntime's C code patterns (src/cruntime/op.c)
- The issue only manifests when stdout is not a TTY

This points to a TCC ARM64 code generation bug related to:
- Threaded code execution (function pointer dispatch)
- Interaction with non-TTY file descriptors

## Workaround

Compile the generated C files with clang/gcc manually instead of using `moon test --target native`.

## Related

- GitHub Issue: https://github.com/moonbitlang/moonbit-docs/issues/1114
