- Only use functions from `memory_helpers.h` for Heap memory management.
  Don't use the std library memory functions directly!
- All custom data-types used in the projrct, should be passed to functions as pointers.
- When its necessary to copy, should use data-type specific copy function.
- Never do `malloc(0)` and `realloc(ptr, 0)`.
