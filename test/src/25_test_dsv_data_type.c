#include "dsv_data_type.h"
#include "shared/test_suite_dsvio.c"
#include <dsvio/dsv_data_types.h>
#include <stdint.h>

dsv_dsvio_api_t dsvio_api = NULL;

static dsv_dtype_t create_unsigned(size_t num_bytes) {
  return dsvio_api->data_types.create_unsigned(num_bytes);
}

static dsv_dtype_t create_signed(size_t num_bytes) {
  return dsvio_api->data_types.create_signed(num_bytes);
}

static dsv_dtype_t create_float(size_t num_bytes) {
  return dsvio_api->data_types.create_float(num_bytes);
}

static dsv_dtype_t create_string(size_t max_len) {
  return dsvio_api->data_types.create_string(max_len);
}

static dsv_dtype_t create_category(
  size_t num_bytes,
  size_t num_categories,
  char const *category_labels[num_categories]
) {
  return dsvio_api->data_types
    .create_category(num_bytes, num_categories, category_labels);
}

Test(dsvio_test, data_type_api_is_loaded) {
  cr_assert_neq(dsvio_api, NULL);
  cr_assert_neq(dsvio_api->data_types.create_unsigned, NULL);
  cr_assert_neq(dsvio_api->data_types.create_signed, NULL);
  cr_assert_neq(dsvio_api->data_types.create_float, NULL);
  cr_assert_neq(dsvio_api->data_types.create_string, NULL);
  cr_assert_neq(dsvio_api->data_types.create_category, NULL);
}

Test(dsvio_test, creates_unsigned_data_types) {
  dsv_dtype_t dtype;

  dtype = create_unsigned(sizeof(uint8_t));
  cr_assert_eq(dtype.kind, DSV_DTYPE_UNSIGNED_8);
  cr_assert_eq(dtype.value.num_bytes, sizeof(uint8_t));

  dtype = create_unsigned(sizeof(uint16_t));
  cr_assert_eq(dtype.kind, DSV_DTYPE_UNSIGNED_16);
  cr_assert_eq(dtype.value.num_bytes, sizeof(uint16_t));

  dtype = create_unsigned(sizeof(uint32_t));
  cr_assert_eq(dtype.kind, DSV_DTYPE_UNSIGNED_32);
  cr_assert_eq(dtype.value.num_bytes, sizeof(uint32_t));

  dtype = create_unsigned(sizeof(uint64_t));
  cr_assert_eq(dtype.kind, DSV_DTYPE_UNSIGNED_64);
  cr_assert_eq(dtype.value.num_bytes, sizeof(uint64_t));

  dtype = create_unsigned(0);
  cr_assert_eq(dtype.kind, DSV_DTYPE_NULL);

  dtype = create_unsigned(SIZE_MAX);
  cr_assert_eq(dtype.kind, DSV_DTYPE_NULL);
}

Test(dsvio_test, creates_signed_data_types) {
  dsv_dtype_t dtype;

  dtype = create_signed(sizeof(int8_t));
  cr_assert_eq(dtype.kind, DSV_DTYPE_SIGNED_8);
  cr_assert_eq(dtype.value.num_bytes, sizeof(int8_t));

  dtype = create_signed(sizeof(int16_t));
  cr_assert_eq(dtype.kind, DSV_DTYPE_SIGNED_16);
  cr_assert_eq(dtype.value.num_bytes, sizeof(int16_t));

  dtype = create_signed(sizeof(int32_t));
  cr_assert_eq(dtype.kind, DSV_DTYPE_SIGNED_32);
  cr_assert_eq(dtype.value.num_bytes, sizeof(int32_t));

  dtype = create_signed(sizeof(int64_t));
  cr_assert_eq(dtype.kind, DSV_DTYPE_SIGNED_64);
  cr_assert_eq(dtype.value.num_bytes, sizeof(int64_t));

  dtype = create_signed(0);
  cr_assert_eq(dtype.kind, DSV_DTYPE_NULL);

  dtype = create_signed(SIZE_MAX);
  cr_assert_eq(dtype.kind, DSV_DTYPE_NULL);
}

Test(dsvio_test, creates_no_float_data_type) {
  dsv_dtype_t dtype = create_float(sizeof(float));
  cr_assert_eq(dtype.kind, DSV_DTYPE_NULL);

  dtype = create_float(sizeof(double));
  cr_assert_eq(dtype.kind, DSV_DTYPE_NULL);
}

Test(dsvio_test, creates_string_data_types) {
  dsv_dtype_t dtype = create_string(1);
  cr_assert_eq(dtype.kind, DSV_DTYPE_STRING);
  cr_assert_eq(dtype.value.max_len, 1);

  dtype = create_string(64);
  cr_assert_eq(dtype.kind, DSV_DTYPE_STRING);
  cr_assert_eq(dtype.value.max_len, 64);

  dtype = create_string(0);
  cr_assert_eq(dtype.kind, DSV_DTYPE_NULL);

  dtype = create_string(SIZE_MAX);
  cr_assert_eq(dtype.kind, DSV_DTYPE_NULL);
}

Test(dsvio_test, creates_category_data_types) {
  static char const *labels[UINT16_MAX + 2] = {"red", "green", "blue"};
  dsv_dtype_t dtype;

  dtype = create_category(sizeof(uint8_t), UINT8_MAX, labels);
  cr_assert_eq(dtype.kind, DSV_DTYPE_CATEGORY);
  cr_assert_eq(dtype.value.category.num_bytes, sizeof(uint8_t));
  cr_assert_eq(dtype.value.category.num_categories, UINT8_MAX);
  cr_assert_eq(dtype.value.category.category_labels, labels);

  dtype = create_category(sizeof(uint8_t), UINT8_MAX + 1, labels);
  cr_assert_eq(dtype.kind, DSV_DTYPE_CATEGORY);
  cr_assert_eq(dtype.value.category.num_bytes, sizeof(uint8_t));
  cr_assert_eq(dtype.value.category.num_categories, UINT8_MAX + 1);
  cr_assert_eq(dtype.value.category.category_labels, labels);

  dtype = create_category(sizeof(uint16_t), UINT16_MAX, labels);
  cr_assert_eq(dtype.kind, DSV_DTYPE_CATEGORY);
  cr_assert_eq(dtype.value.category.num_bytes, sizeof(uint16_t));
  cr_assert_eq(dtype.value.category.num_categories, UINT16_MAX);
  cr_assert_eq(dtype.value.category.category_labels, labels);

  dtype = create_category(sizeof(uint16_t), UINT16_MAX + 1, labels);
  cr_assert_eq(dtype.kind, DSV_DTYPE_CATEGORY);
  cr_assert_eq(dtype.value.category.num_bytes, sizeof(uint16_t));
  cr_assert_eq(dtype.value.category.num_categories, UINT16_MAX + 1);
  cr_assert_eq(dtype.value.category.category_labels, labels);

  dtype = create_category(sizeof(uint8_t), UINT8_MAX + 2, labels);
  cr_assert_eq(dtype.kind, DSV_DTYPE_NULL);

  dtype = create_category(sizeof(uint16_t), UINT16_MAX + 2, labels);
  cr_assert_eq(dtype.kind, DSV_DTYPE_NULL);

  dtype = create_category(sizeof(uint32_t), 1, labels);
  cr_assert_eq(dtype.kind, DSV_DTYPE_NULL);

  dtype = create_category(sizeof(uint8_t), 1, labels);
  cr_assert_eq(dtype.kind, DSV_DTYPE_CATEGORY);

  dtype = create_category(sizeof(uint8_t), 0, labels);
  cr_assert_eq(dtype.kind, DSV_DTYPE_NULL);

  dtype = create_category(sizeof(uint8_t), SIZE_MAX, labels);
  cr_assert_eq(dtype.kind, DSV_DTYPE_NULL);

  dtype = create_category(SIZE_MAX, 1, labels);
  cr_assert_eq(dtype.kind, DSV_DTYPE_NULL);

  dtype = create_category(sizeof(uint8_t), 10, NULL);
  cr_assert_eq(dtype.kind, DSV_DTYPE_NULL);
}
