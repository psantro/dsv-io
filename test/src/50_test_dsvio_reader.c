#include "dsvio_reader.h"
#include "shared/test_suite_dsvio.c"

/**
 * @brief Construct a new Test object
 *
 */
Test(dsvio_tests, always_passes) {
  dsvio_dummy_read_dsv_t dsvio_dummmy_read_dsv =
    (dsvio_dummy_read_dsv_t)dlsym(libdsvio, "dsvio_dummy_read_dsv");
  cr_assert_neq(
    dsvio_dummmy_read_dsv,
    NULL,
    "Could not find symbol 'dsvio_dummy_read_dsv' in the shared library"
  );

  int error_code = dsvio_dummmy_read_dsv();
  cr_assert_eq(error_code, 0, "dummy_read_dsv() returned %d", error_code);
}
