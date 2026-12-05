#include "vector_type.h"
#include "helpers.h"
#include "memory_helpers.h"
#include "string_type.h"
#include "types.h"
#include <stddef.h>

Vector VectorNew(Type item_type) {
  if (!TypeIsValid(item_type))
    panic("internal-error: Invalid item_type passed to VectorNew().");

  Vector v = {0};

  v.item_type = item_type;
  v.cap = sizeof(VectorItem) * 8;
  v.items = new (v.cap);

  return v;
}

void VectorResize(Vector *v, size_t capacity) {
  if (v == NULL)
    panic("internal-error: NULL passed to VectorResize().");

  if (v->items == NULL)
    panic("internal-error: Already freed Vector is passed to VectorResize().");

  if (sizeof(VectorItem) * capacity <= v->cap)
    return;

  v->cap = sizeof(VectorItem) * capacity;
  v->items = resize(v->items, v->cap);
}

void VectorAppend(Vector *v, VectorItem *item) {
  if (v == NULL || item == NULL)
    panic("internal-error: NULL passsed to VectorAppend().");

  if (v->items == NULL)
    panic("internal-error: Already freed Vector is passed to VectorAppend().");

  if (v->cap < sizeof(VectorItem) * (v->len + 1)) {
    v->cap = v->cap * 2;
    v->items = resize(v->items, v->cap);
  }

  v->items[v->len] = VectorItemCopy(v->item_type, item);
  v->len += 1;
}

VectorItem VectorItemCopy(Type item_type, VectorItem *item) {
  if (!TypeIsValid(item_type))
    panic("internal-error: Invalid item_type passed to VectorItemCopy().");

  if (item == NULL)
    panic("internal-error: NULL passed to VectorItemCopy().");

  VectorItem new_item = {0};

  if (item_type == StringType) {
    new_item.s = StringCopy(&item->s);
  } else {
    panic("internal-error: Support for this type is not implemented in "
          "VectorItemCopy().");
  }

  return new_item;
}

void VectorFree(Vector *v) {
  if (v == NULL)
    panic("internal-error: NULL passed to VectorFree().");

  if (v->items == NULL)
    panic("internal-error: Already freed Vector is passed to VectorFree().");

  size_t x = 0;
  while (x < v->len) {
    if (v->item_type == StringType) {
      StringFree(&v->items[x].s);
    }
    x += 1;
  }

  v->len = 0;
  v->cap = 0;
  delete (v->items);
  v->items = NULL;
}
