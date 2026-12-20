#include "dsv_writer.h"
#include "shared/test_suite_dsvio.c"

/**
 * @brief Construct a new Test object
 *
 */
Test(dsvio_test, dummy_writer_is_available) {
  dsv_writer_dummy_fn_t dummy_write =
    (dsv_writer_dummy_fn_t)dlsym(libdsvio, "dsv_writer_dummy_write");
  cr_assert_neq(
    dummy_write,
    NULL,
    "Could not find symbol 'dsv_writer_dummy_write' in the shared library"
  );

  int error_code = dummy_write();
  cr_assert_eq(error_code, 0, "dummy_write() returned %d", error_code);
}
