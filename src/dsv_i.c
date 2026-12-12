#include "test.h"
#include <stdio.h>

void dsv_example(void) {
  printf("This is an example function from dsv_i.c\n");

  TestStruct test = {.id = 1, .name = "Test Name"};
  printf("TestStruct: id = %d, name = %s\n", test.id, test.name);
}
