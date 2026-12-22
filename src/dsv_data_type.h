#ifndef DSV_DATA_TYPE_H
#define DSV_DATA_TYPE_H

#include <stddef.h>

enum dsv_dtype_kind {
  DSV_DTYPE_NULL,
  DSV_DTYPE_UNSIGNED_8,
  DSV_DTYPE_UNSIGNED_16,
  DSV_DTYPE_UNSIGNED_32,
  DSV_DTYPE_UNSIGNED_64,
  DSV_DTYPE_SIGNED_8,
  DSV_DTYPE_SIGNED_16,
  DSV_DTYPE_SIGNED_32,
  DSV_DTYPE_SIGNED_64,
  DSV_DTYPE_STRING,
  DSV_DTYPE_CATEGORY
};

union dsv_dtype_value {
  size_t num_bytes;
  size_t max_len;
  struct dsv_category_meta {
    size_t num_bytes;
    size_t num_categories;
    char const *const *category_labels;
  } category;
};

struct dsv_dtype {
  enum dsv_dtype_kind kind;
  union dsv_dtype_value value;
};

#endif
