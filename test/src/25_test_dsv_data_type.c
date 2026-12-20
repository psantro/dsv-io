#include "shared/test_suite_dsvio.c"

dsv_dsvio_api_t dsvio_api = NULL;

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
