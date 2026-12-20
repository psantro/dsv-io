#include "dsv_data_type.h"
#include "shared/test_suite_dsvio.c"
#include <criterion/internal/assert.h>
#include <dlfcn.h>
#include <stdint.h>

Test(dsvio_test, load_unsigned_data_type_constructor) {
  cr_assert_neq(
    dsvio_api,
    NULL,
    "the dsv API was not initialized by the suite fixture"
  );
  cr_assert_neq(
    dsvio_api->data_types.create_unsigned,
    NULL,
    "`dsv_dtype_create_unsigned` was not loaded into the data type API"
  );
}
