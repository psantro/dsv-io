#include "dsv_data_type.h"
#include <stdint.h>

struct dsv_dtype {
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
  } meta;
  union dsv_dtype_data {
    size_t num_bytes;
    size_t max_len;
    struct dsv_cat_meta {
      size_t num_bytes;
      size_t num_cats;
      char const *cats_labels;
    } cats;
  } data;
};

static dsv_dtype_t DSV_NUL = {.meta = DSV_DTYPE_NUL};

dsv_dtype_t dsv_u(size_t num_bytes) {
  switch (num_bytes) {
#ifdef UINT8_MAX
  case sizeof(uint8_t):
    return (dsv_dtype_t){.meta = DSV_DTYPE_U08, .data.num_bytes = num_bytes};
#endif
#ifdef UINT16_MAX
  case sizeof(uint16_t):
    return (dsv_dtype_t){.meta = DSV_DTYPE_U16, .data.num_bytes = num_bytes};
#endif
#ifdef UINT32_MAX
  case sizeof(uint32_t):
    return (dsv_dtype_t){.meta = DSV_DTYPE_U32, .data.num_bytes = num_bytes};
#endif
#ifdef UINT64_MAX
  case sizeof(uint64_t):
    return (dsv_dtype_t){.meta = DSV_DTYPE_U64, .data.num_bytes = num_bytes};
#endif
  default:
    return DSV_NUL;
  }
}

dsv_dtype_t dsv_i(size_t num_bytes) {
  switch (num_bytes) {
#ifdef INT8_MAX
  case sizeof(int8_t):
    return (dsv_dtype_t){.meta = DSV_DTYPE_I08, .data.num_bytes = num_bytes};
#endif
#ifdef INT16_MAX
  case sizeof(int16_t):
    return (dsv_dtype_t){.meta = DSV_DTYPE_I16, .data.num_bytes = num_bytes};
#endif
#ifdef INT32_MAX
  case sizeof(int32_t):
    return (dsv_dtype_t){.meta = DSV_DTYPE_I32, .data.num_bytes = num_bytes};
#endif
#ifdef INT64_MAX
  case sizeof(int64_t):
    return (dsv_dtype_t){.meta = DSV_DTYPE_I64, .data.num_bytes = num_bytes};
#endif
  default:
    return DSV_NUL;
  }
}

dsv_dtype_t dsv_str(size_t max_len) {
  if (max_len == 0 || max_len == SIZE_MAX)
    return DSV_NUL;

  return (dsv_dtype_t){.meta = DSV_DTYPE_STR, .data.max_len = max_len};
}

dsv_dtype_t
dsv_cat(size_t num_bytes, size_t num_cats, char const *cats_labels) {
  if (num_cats == 0 || cats_labels == NULL)
    return DSV_NUL;

  switch (num_bytes) {
#ifdef UINT8_MAX
  case sizeof(uint8_t):
    if (num_cats - 1 <= UINT8_MAX)
      break;
    return DSV_NUL;
#endif
#ifdef UINT16_MAX
  case sizeof(uint16_t):
    if (num_cats - 1 <= UINT16_MAX)
      break;
    return DSV_NUL;
#endif
  default:
    return DSV_NUL;
  }

  return (dsv_dtype_t){
    .meta = DSV_DTYPE_CAT,
    .data.cats =
      {.num_bytes = num_bytes, .num_cats = num_cats, .cats_labels = cats_labels}
  };
}
