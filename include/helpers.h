#ifndef HELPERS_H
#define HELPERS_H

#include "stdbool.h"
#include "string_type.h"
#include "types.h"
void panic(char *msg);
void print(String *s);
bool TypeIsValid(Type type);

#endif
