#include "memory_helpers.h"
#include "helpers.h"
#include <stdlib.h>

void *new (size_t bytes) {
  void *ptr = malloc(bytes);
  if (ptr == NULL)
    panic("internal-error: Memory allocation failed.");

  return ptr;
}

void *resize(void *ptr, size_t bytes) {
  void *result = realloc(ptr, bytes);
  if (result == NULL)
    panic("internal-error: Memory reallocation failed.");

  return result;
}

void delete (void *ptr) {
  if (ptr == NULL)
    return;

  free(ptr);
}
