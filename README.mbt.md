# TCC SIGBUS on ARM64 macOS - Reproduction

## Issue

`moon test --target native` crashes with SIGBUS when running tests that involve large generated C files (17MB+) compiled with TCC on ARM64 macOS.

The same tests pass when compiled with clang.

## Environment

- macOS ARM64 (Apple Silicon)
- MoonBit toolchain using internal TCC
- Large MoonBit projects (e.g., wasm5 with ~17MB generated C code)

## Reproduction

This minimal reproduction doesn't trigger the bug because the generated code is too small.
To reproduce the actual bug:

```bash
# Clone wasm5
git clone https://github.com/moonbitlang/wasm5
cd wasm5

# Run tests - this will SIGBUS
moon test --target native

# Verify it's TCC-specific by compiling with clang manually:
# 1. Build to generate C files
moon build --target native --debug

# 2. Compile with clang
clang -I$HOME/.moon/include -L$HOME/.moon/lib -g \
  -DMOONBIT_NATIVE_NO_SYS_HEADER -fPIC -DMOONBIT_USE_SHARED_RUNTIME \
  _build/native/debug/test/libruntime.dylib \
  _build/native/debug/test/.mooncakes/moonbitlang/async/internal/c_buffer/libc_buffer.dylib \
  _build/native/debug/test/.mooncakes/moonbitlang/async/os_error/libos_error.dylib \
  _build/native/debug/test/.mooncakes/moonbitlang/async/internal/fd_util/libfd_util.dylib \
  _build/native/debug/test/.mooncakes/moonbitlang/async/internal/time/libtime.dylib \
  _build/native/debug/test/.mooncakes/moonbitlang/async/internal/event_loop/libevent_loop.dylib \
  _build/native/debug/test/.mooncakes/moonbitlang/async/fs/libfs.dylib \
  _build/native/debug/test/.mooncakes/moonbitlang/async/process/libprocess.dylib \
  _build/native/debug/test/src/runtime/libruntime.dylib \
  _build/native/debug/test/src/cruntime/libcruntime.dylib \
  _build/native/debug/test/test/test.blackbox_test.c \
  -o /tmp/test_clang

# 3. Run with clang-compiled binary - WORKS
/tmp/test_clang "reference_test.mbt:0-233"

# 4. Compile with TCC
grep -v "^-run" _build/native/debug/test/test/test.blackbox_test.rspfile > /tmp/rsp.txt
~/.moon/bin/internal/tcc @/tmp/rsp.txt -o /tmp/test_tcc

# 5. Run with TCC-compiled binary - SIGBUS
/tmp/test_tcc "reference_test.mbt:0-233"
# Exit code: 138 (128 + 10 = SIGBUS)
```

## Analysis

- TCC compilation succeeds (no errors)
- TCC-compiled executable crashes with SIGBUS when executed
- clang-compiled executable works correctly
- The issue appears to be in TCC's ARM64 code generation for large codebases (~17MB C file)

## Workaround

Use `moon build --target native` and compile the generated C files with clang/gcc manually.
