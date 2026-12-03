#include "string_type.h"
#include "helpers.h"
#include "memory_helpers.h"
#include <stdlib.h>
#include <string.h>

String StringNew(char *text) {
  if (text == NULL)
    panic("internal-error: NULL passed to StringNew().");

  String s = {0};
  s.len = strlen(text);
  s.cap = sizeof(char) * (s.len + 1);
  s.s = new (s.cap);

  strcpy(s.s, text);

  return s;
}

void StringFree(String *s) {
  if (s == NULL)
    panic("internal-error: NULL passed to StringFree()");

  s->len = 0;
  s->cap = 0;
  delete (s->s);
}
