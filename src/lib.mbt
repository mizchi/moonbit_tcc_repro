///|
/// Minimal reproduction for TCC SIGBUS on ARM64 macOS
/// This tests threaded code execution with function pointers

extern "C" fn nop_fn() -> UInt64 = "nop_fn"
extern "C" fn add_fn() -> UInt64 = "add_fn"
extern "C" fn end_fn() -> UInt64 = "end_fn"
extern "C" fn execute_simple() -> Int64 = "execute_simple"

///|
pub fn get_nop() -> UInt64 {
  nop_fn()
}

///|
pub fn get_add() -> UInt64 {
  add_fn()
}

///|
pub fn get_end() -> UInt64 {
  end_fn()
}

///|
pub fn run_simple() -> Int64 {
  execute_simple()
}
