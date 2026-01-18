#include <stdint.h>
#include <stdlib.h>
#include <string.h>

// Simulate CRuntime structure
typedef struct {
    uint64_t* pc;
    uint64_t* sp;
    uint8_t* mem;
} CRuntime;

typedef void (*OpFn)(CRuntime* rt);

// Forward declarations
static void op_nop(CRuntime* rt);
static void op_add(CRuntime* rt);
static void op_end(CRuntime* rt);

static void op_nop(CRuntime* rt) {
    ((OpFn)*rt->pc++)(rt);
}

static void op_add(CRuntime* rt) {
    rt->sp--;
    rt->sp[-1] += rt->sp[0];
    ((OpFn)*rt->pc++)(rt);
}

static void op_end(CRuntime* rt) {
    // Stop execution
}

uint64_t nop_fn(void) { return (uint64_t)op_nop; }
uint64_t add_fn(void) { return (uint64_t)op_add; }
uint64_t end_fn(void) { return (uint64_t)op_end; }

// Execute a simple program: push 1, push 2, add, end -> result should be 3
int64_t execute_simple(void) {
    CRuntime rt;
    uint64_t code[4];
    uint64_t stack[16];

    // Setup code: nop, add, end
    code[0] = (uint64_t)op_nop;
    code[1] = (uint64_t)op_add;
    code[2] = (uint64_t)op_end;

    // Setup stack with initial values
    stack[0] = 1;
    stack[1] = 2;

    rt.pc = code;
    rt.sp = &stack[2];
    rt.mem = NULL;

    // Start execution
    ((OpFn)*rt.pc++)(  &rt);

    return (int64_t)stack[0];
}
