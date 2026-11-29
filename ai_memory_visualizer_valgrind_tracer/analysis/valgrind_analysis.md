
# Valgrind & AI Memory Tracer

## 1. Tools and Commands

Valgrind version: 3.18.1

The programs were compiled using make.

Commands used:

    valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./heap_example

    valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./aliasing_example

## 2. Heap Example

### Valgrind Results

- Total allocations: 5
- Total frees: 4
- Total allocated memory: 1066 bytes
- Definitely lost: 6 bytes in 1 block
- Error summary: 1 error

### Error Analysis

Error type: Memory leak (definitely lost).

At line 14, malloc allocates memory for
the Person structure.

At line 21, another malloc allocates memory
for the person's name.

At line 51, person_new creates Alice.

Bob's name and structure are correctly freed
at lines 66 and 67.

However, at line 69, person_free_partial
is called for Alice.

This function only frees the structure
at line 41.

The memory allocated for Alice's name
is not freed.

The name contains five characters and
one null terminator, making six bytes.

### Memory Map

Before freeing Alice:

    Stack        Heap          Heap
    alice -----> Person -----> "Alice\0"

After freeing Alice:

    Stack        Heap          Heap
    alice --X--> Freed         "Alice\0"
                               6 bytes lost

The name allocation remains allocated,
but the pointer needed to access it is lost.

This is a memory leak due to lost ownership.

Valgrind identifies the allocation at line 21
and the function call at line 51.

No invalid reads, invalid writes, or use of
uninitialized memory were reported in this run.

## 3. Aliasing Example

### Valgrind Results

- Total allocations: 2
- Total frees: 2
- Total allocated memory: 1044 bytes
- Memory leaks: 0 bytes
- Invalid reads: 2
- Invalid writes: 1
- Error summary: 3 errors

### Memory Allocation and Aliasing

At line 12, malloc allocates 20 bytes
for five integers.

At line 34, b = a makes both pointers
refer to the same heap allocation.

The observed address was 0x4a8c480
for both pointers.

Before free:

    a ----+
          +----> [0][11][22][33][44]
    b ----+

At line 38, free(a) releases the allocation.

After free:

    a ----+
          +--X--> Freed memory
    b ----+

Both pointers become dangling pointers.

### Error 1: Invalid Read

- Line: 42
- Operation: Reading b[2]
- Access size: 4 bytes
- Address: 0x4a8c488
- Offset: 8 bytes

The third integer is located eight bytes
from the beginning of the allocation.

The allocation was already freed at line 38.

Reading b[2] is a use-after-free error.

Valgrind reported an invalid read even
though the program printed 22.

### Error 2: Invalid Write

- Line: 44
- Operation: b[3] = 1234
- Access size: 4 bytes
- Address: 0x4a8c48c
- Offset: 12 bytes

The program writes to the fourth integer
after its memory has been freed.

This is an invalid write caused by
use-after-free.

### Error 3: Invalid Read

- Line: 45
- Operation: Reading b[3]
- Access size: 4 bytes
- Address: 0x4a8c48c
- Offset: 12 bytes

The program reads the same freed memory
after writing 1234 to it.

Writing to freed memory does not restore
its lifetime.

Therefore, this is another invalid read.

### Memory Leak Summary

All heap blocks were freed.

There are no memory leaks, but the program
still contains three memory access errors.

No use of uninitialized memory was
reported in this run.

## 4. AI Review and Correction

### AI Prompt

Explain the Valgrind results and connect
each error to memory allocation, ownership,
and object lifetime.

### AI Inaccuracy

The earlier AI explanation of heap_example
focused on four heap allocations for
Alice and Bob.

This was incomplete as a description of
the total runtime heap usage.

### Correction

Valgrind reported five allocations
and four frees.

The source code contains four successful
explicit allocations for the two people.

However, runtime libraries can also
allocate memory internally.

The additional allocation may come from
standard I/O operations such as printf.

The exact source of the extra allocation
is not confirmed by the provided log.

The confirmed memory leak is the six-byte
allocation for Alice's name.

### Evidence

Valgrind reported:

    total heap usage: 5 allocs, 4 frees,
    1066 bytes allocated

    definitely lost: 6 bytes in 1 blocks

The allocation trace identifies
person_new at line 21 and main at line 51.

This shows why AI explanations must be
checked against actual runtime evidence.

## 5. Comparison with Memory Maps

The memory maps show that a and b point
to the same heap allocation.

Valgrind confirms that all three invalid
accesses occur inside the same freed
20-byte block.

The normal execution printed 100516057
when reading b[2] after free.

The Valgrind execution printed 22.

Both accesses are invalid because the
allocated object's lifetime has ended.

## 6. Conclusion

Valgrind helped identify memory leaks
and use-after-free errors.

A program can finish without crashing
and still contain memory errors.

Memory must be accessed only during
its valid lifetime.

Every allocated heap object must have
a clear owner responsible for freeing it.

AI analysis should be verified using
source code and actual execution results.

## References

- Program source code
- Valgrind runtime output
- Task 0 memory maps
- AI-assisted analysis
- https://valgrind.org/docs/manual/manual.html
- CERT C MEM30-C

