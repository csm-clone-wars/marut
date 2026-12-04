#ifndef STRING_TYPE_H
#define STRING_TYPE_H

#include <stddef.h>
typedef struct {
  char *s;
  size_t len;
  size_t cap;
} String;

String StringNew(const char *text);
void StringFree(String *s);
String StringCopy(String *s);

#endif
