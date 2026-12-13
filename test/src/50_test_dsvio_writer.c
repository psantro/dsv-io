#include "dsvio_writer.h"
#include "shared/test_suite_dsvio.c"

/**
 * @brief Construct a new Test object
 *
 */
Test(dsvio_tests, always_passes) {
  dsvio_dummy_write_dsv_t dsvio_dummmy_write_dsv =
    (dsvio_dummy_write_dsv_t)dlsym(libdsvio, "dsvio_dummy_write_dsv");
  cr_assert_neq(
    dsvio_dummmy_write_dsv,
    NULL,
    "Could not find symbol 'dsvio_dummy_write_dsv' in the shared library"
  );

  int error_code = dsvio_dummmy_write_dsv();
  cr_assert_eq(error_code, 0, "dummy_write_dsv() returned %d", error_code);
}
