#include "helpers.h"
#include <stdio.h>
#include <stdlib.h>

void panic(char *msg) {
  puts(msg);
  exit(1);
}

void print(String *s) {
  if (s == NULL)
    panic("internal-error: NULL passed to print().");

  if (s->s == NULL)
    panic("internal-error: Already freed String passed to print().");

  puts(s->s);
}

bool TypeIsValid(Type type) {
  switch (type) {
  case StringType:
    return true;
  default:
    return false;
  }
}
