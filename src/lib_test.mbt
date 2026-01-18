///|
test "extern_c_fn_ptr" {
  // Just check function pointers are non-zero
  inspect(get_nop() != 0, content="true")
  inspect(get_add() != 0, content="true")
  inspect(get_end() != 0, content="true")
}

///|
test "threaded_code_execution" {
  // Execute threaded code: 1 + 2 = 3
  let result = run_simple()
  inspect(result, content="3")
}
