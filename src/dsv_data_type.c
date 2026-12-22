#include "dsv_data_type.h"
#include <dsvio/dsv_data_types.h>
#include <stdint.h>

static dsv_dtype_t dsv_null_dtype = {.kind = DSV_DTYPE_NULL};

dsv_dtype_t dsv_dtype_create_unsigned(size_t num_bytes) {
  switch (num_bytes) {
  case sizeof(uint8_t):
    return (
      dsv_dtype_t
    ){.kind = DSV_DTYPE_UNSIGNED_8, .value.num_bytes = num_bytes};
  case sizeof(uint16_t):
    return (
      dsv_dtype_t
    ){.kind = DSV_DTYPE_UNSIGNED_16, .value.num_bytes = num_bytes};
  case sizeof(uint32_t):
    return (
      dsv_dtype_t
    ){.kind = DSV_DTYPE_UNSIGNED_32, .value.num_bytes = num_bytes};
  case sizeof(uint64_t):
    return (
      dsv_dtype_t
    ){.kind = DSV_DTYPE_UNSIGNED_64, .value.num_bytes = num_bytes};
  default:
    return dsv_null_dtype;
  }
}

dsv_dtype_t dsv_dtype_create_signed(size_t num_bytes) {
  switch (num_bytes) {
  case sizeof(int8_t):
    return (
      dsv_dtype_t
    ){.kind = DSV_DTYPE_SIGNED_8, .value.num_bytes = num_bytes};
  case sizeof(int16_t):
    return (
      dsv_dtype_t
    ){.kind = DSV_DTYPE_SIGNED_16, .value.num_bytes = num_bytes};
  case sizeof(int32_t):
    return (
      dsv_dtype_t
    ){.kind = DSV_DTYPE_SIGNED_32, .value.num_bytes = num_bytes};
  case sizeof(int64_t):
    return (
      dsv_dtype_t
    ){.kind = DSV_DTYPE_SIGNED_64, .value.num_bytes = num_bytes};
  default:
    return dsv_null_dtype;
  }
}

dsv_dtype_t dsv_dtype_create_float(size_t num_bytes) {
  (void)num_bytes;
  return dsv_null_dtype;
}

dsv_dtype_t dsv_dtype_create_string(size_t max_len) {
  if (max_len == 0 || max_len == SIZE_MAX)
    return dsv_null_dtype;

  return (dsv_dtype_t){.kind = DSV_DTYPE_STRING, .value.max_len = max_len};
}

dsv_dtype_t dsv_dtype_create_category(
  size_t num_bytes, size_t num_cats, char const *cats_labels[num_cats]
) {
  if (num_cats == 0 || cats_labels == NULL)
    return dsv_null_dtype;

  switch (num_bytes) {
  case sizeof(uint8_t):
    if (num_cats - 1 <= UINT8_MAX)
      break;
    return dsv_null_dtype;
  case sizeof(uint16_t):
    if (num_cats - 1 <= UINT16_MAX)
      break;
    return dsv_null_dtype;
  default:
    return dsv_null_dtype;
  }

  return (dsv_dtype_t){
    .kind = DSV_DTYPE_CATEGORY,
    .value.category = {
      .num_bytes = num_bytes,
      .num_categories = num_cats,
      .category_labels = cats_labels
    }
  };
}
