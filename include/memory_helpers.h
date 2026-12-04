#ifndef MEMORY_HELPERS_H
#define MEMORY_HELPERS_H

#include <stddef.h>
void *new (size_t bytes);
void *resize(void *ptr, size_t bytes);
void delete (void *ptr);

#endif
