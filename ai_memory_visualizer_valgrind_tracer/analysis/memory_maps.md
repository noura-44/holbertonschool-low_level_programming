
# AI Memory Visualizer

## 1. Stack Example

The program demonstrates recursion and stack frames.

The program was compiled using make and executed
without Valgrind.

### Memory Map

At recursion depth 3:

Stack (top)
+--------------------------+
| walk_stack depth = 3     |
| marker = 30              |
+--------------------------+
| walk_stack depth = 2     |
| marker = 20              |
+--------------------------+
| walk_stack depth = 1     |
| marker = 10              |
+--------------------------+
| walk_stack depth = 0     |
| marker = 0               |
+--------------------------+
| main()                   |
+--------------------------+
Stack (bottom)

Each recursive call has its own local variables.

### Observed Addresses

| Depth | Marker | Address |
|-------|--------|---------|
| 0 | 0 | 0x7ffdb4a34b94 |
| 1 | 10 | 0x7ffdb4a34b64 |
| 2 | 20 | 0x7ffdb4a34b34 |
| 3 | 30 | 0x7ffdb4a34b04 |

The different addresses show that each recursive
call has a separate marker variable.

### Local Variables

The dump_frame function creates:

- local_int
- local_buf[16]
- p_local

At depth 0:

Stack: dump_frame()
+-----------------------------+
| local_int = 100             |
| local_buf = ['A', '\0', ...] |
| p_local ----------------+   |
|                         |   |
| local_int <-------------+   |
+-----------------------------+

Only the first two elements of local_buf are
initialized.

The pointer p_local points to local_int.
Both addresses were 0x7ffdb4a34b44 at depth 0.

### Object Lifetime

The marker variable remains alive until its
walk_stack call returns.

The variables inside dump_frame stop being valid
when dump_frame returns.

The enter and exit calls create separate local
objects, even when their addresses are reused.

The recursive calls return in reverse order:
3, 2, 1, 0.

There are no explicit heap allocations in this
program.

## 2. Aliasing Example

The program demonstrates pointer aliasing and
use-after-free.

### Step 1: Heap Allocation

At line 12, malloc allocates memory for five
integers.

Stack: make_numbers()
arr ----+
        |
        v
Heap: [0][11][22][33][44]

The local pointer arr ends its lifetime when
make_numbers returns, but the allocated heap
memory remains valid.

The allocation address is returned to main.

### Step 2: Pointer Aliasing

At line 34, b = a copies the address.

Stack                   Heap
a ----+                 
      +---------------> [0][11][22][33][44]
b ----+

Both pointers refer to the same allocation.

Observed output:

a = 0x560d2661c6b0
b = 0x560d2661c6b0
a[2] = 22
b[2] = 22

No new heap memory is allocated by b = a.

### Step 3: Freeing Memory

At line 38, free(a) releases the heap allocation.

Stack                   Heap
a ----+
      +---- X --------> Freed memory
b ----+

Both a and b are now dangling pointers.

The pointer variables still exist, but the
allocated object's lifetime has ended.

The main function is responsible for freeing
the allocation once.

### Step 4: Invalid Memory Access

Line 42 reads b[2] after free.

Observed value: 100516057

This is an invalid read.

Line 44 writes 1234 to b[3].

This is an invalid write.

Line 45 reads b[3] again, which is another
invalid read.

These operations are use-after-free and cause
undefined behavior.

The program printed 1234 without crashing,
but this does not mean the access was valid.

## 3. AI Review

### AI Prompt

Explain the memory behavior of the programs
using stack and heap maps, pointer aliasing,
and object lifetimes.

### Original AI Explanation

The initial AI memory map showed b as NULL
before the assignment b = a.

However, the earlier explanation did not
fully describe every invalid access after
free(a).

It mentioned the invalid read at line 42
and the invalid write at line 44, but missed
the additional invalid read at line 45.

### Correction

Line 45 also accesses b[3] after the memory
has been freed.

Writing to freed memory at line 44 does not
restore its lifetime.

Therefore, reading b[3] at line 45 is also
an invalid memory access.

### Evidence

Line 38: free(a);
Line 42: reading b[2]
Line 44: b[3] = 1234;
Line 45: reading b[3]

The program output does not prove that the
freed memory is valid.

## 4. Conclusion

Stack variables have limited lifetimes based
on their scope and function calls.

Heap memory remains allocated until it is
freed.

Multiple pointers can refer to the same
heap allocation.

Freeing that allocation makes access through
all its aliases invalid.

AI explanations must be checked against
the source code and actual program behavior.

## References

- Program source code
- Actual terminal output
- AI-assisted memory analysis
- https://valgrind.org/docs/manual/manual.html

