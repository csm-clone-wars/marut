// Compiler execution starts from here!

#include "helpers.h"
#include "string_type.h"
#include <stdio.h>

int main(int argc, char **argv) {
  String message = StringNew("Marut!");

  print(&message);

  StringFree(&message);
  return 0;
}
