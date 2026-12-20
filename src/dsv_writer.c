#include <stdio.h>

/**
 * @brief A dummy function for writing DSV data.
 * @return 0 always.
 */
int dsv_writer_dummy_write(void) {
  printf("Hello from dsv_writer_dummy_write!\n");
  return 0;
}

/* Compatibility symbol for existing dynamic-library consumers. */
int dsvio_dummy_write_dsv(void) {
  return dsv_writer_dummy_write();
}
