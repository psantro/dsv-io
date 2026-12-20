#include "dsv_data_type.h"
#include <stdint.h>

enum dsv_dtype_meta {
  DSV_DTYPE_NUL,
  DSV_DTYPE_U08,
  DSV_DTYPE_U16,
  DSV_DTYPE_U32,
  DSV_DTYPE_U64,
  DSV_DTYPE_I08,
  DSV_DTYPE_I16,
  DSV_DTYPE_I32,
  DSV_DTYPE_I64,
  DSV_DTYPE_STR,
  DSV_DTYPE_CAT
};

union dsv_dtype_data {
  size_t num_bytes;
  size_t max_len;
  struct dsv_cat_meta {
    size_t num_bytes;
    size_t num_cats;
    char const *cats_labels;
  } cats;
};

struct dsv_dtype {
  enum dsv_dtype_meta meta;
  union dsv_dtype_data data;
};

static dsv_dtype_t dsv_null_dtype = {.meta = DSV_DTYPE_NUL};

dsv_dtype_t dsv_dtype_create_unsigned(size_t num_bytes) {
  switch (num_bytes) {
  case sizeof(uint8_t):
    return (dsv_dtype_t){.meta = DSV_DTYPE_U08, .data.num_bytes = num_bytes};
  case sizeof(uint16_t):
    return (dsv_dtype_t){.meta = DSV_DTYPE_U16, .data.num_bytes = num_bytes};
  case sizeof(uint32_t):
    return (dsv_dtype_t){.meta = DSV_DTYPE_U32, .data.num_bytes = num_bytes};
  case sizeof(uint64_t):
    return (dsv_dtype_t){.meta = DSV_DTYPE_U64, .data.num_bytes = num_bytes};
  default:
    return dsv_null_dtype;
  }
}

dsv_dtype_t dsv_dtype_create_signed(size_t num_bytes) {
  switch (num_bytes) {
  case sizeof(int8_t):
    return (dsv_dtype_t){.meta = DSV_DTYPE_I08, .data.num_bytes = num_bytes};
  case sizeof(int16_t):
    return (dsv_dtype_t){.meta = DSV_DTYPE_I16, .data.num_bytes = num_bytes};
  case sizeof(int32_t):
    return (dsv_dtype_t){.meta = DSV_DTYPE_I32, .data.num_bytes = num_bytes};
  case sizeof(int64_t):
    return (dsv_dtype_t){.meta = DSV_DTYPE_I64, .data.num_bytes = num_bytes};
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

  return (dsv_dtype_t){.meta = DSV_DTYPE_STR, .data.max_len = max_len};
}

dsv_dtype_t dsv_dtype_create_category(
  size_t num_bytes, size_t num_cats, char const *cats_labels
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
    .meta = DSV_DTYPE_CAT,
    .data.cats =
      {.num_bytes = num_bytes, .num_cats = num_cats, .cats_labels = cats_labels}
  };
}

/* Compatibility symbols for existing dynamic-library consumers. */
dsv_dtype_t dsv_u(size_t num_bytes) {
  return dsv_dtype_create_unsigned(num_bytes);
}

dsv_dtype_t dsv_i(size_t num_bytes) {
  return dsv_dtype_create_signed(num_bytes);
}

dsv_dtype_t dsv_str(size_t max_len) {
  return dsv_dtype_create_string(max_len);
}

dsv_dtype_t dsv_cat(
  size_t num_bytes, size_t num_cats, char const *cats_labels
) {
  return dsv_dtype_create_category(num_bytes, num_cats, cats_labels);
}
