// Compiler execution starts from here!

#include "helpers.h"
#include "string_type.h"
#include "types.h"
#include "vector_type.h"
#include <stddef.h>

int main(int argc, char **argv) {
  Vector args = VectorNew(StringType);
  VectorResize(&args, argc);
  int x = 0;
  while (x < argc) {
    VectorItem item = {0};
    item.s = StringNew(argv[x]);
    VectorAppend(&args, &item);
    StringFree(&item.s);
    x += 1;
  }

  size_t y = 0;
  while (y < args.len) {
    print(&args.items[y].s);
    y += 1;
  }

  VectorFree(&args);
  return 0;
}
