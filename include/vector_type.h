#ifndef VECTOR_TYPE_H
#define VECTOR_TYPE_H

#include "string_type.h"
#include "types.h"

typedef union {
  String s;
} VectorItem;

typedef struct {
  Type item_type;
  VectorItem *items;
  size_t len;
  size_t cap;
} Vector;

Vector VectorNew(Type item_type);
void VectorResize(Vector *v, size_t capacity);
void VectorAppend(Vector *v, VectorItem *item);
VectorItem VectorItemCopy(Type item_type, VectorItem *item);
void VectorFree(Vector *v);

#endif
