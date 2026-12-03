#ifndef STRING_TYPE_H
#define STRING_TYPE_H

#include <stddef.h>
typedef struct {
  char *s;
  size_t len;
  size_t cap;
} String;

String StringNew(char *text);
void StringFree(String *s);

#endif
