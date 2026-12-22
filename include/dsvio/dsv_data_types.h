#ifndef DSV_DATA_TYPES_H
#define DSV_DATA_TYPES_H

#include <stddef.h>

typedef struct dsv_dtype dsv_dtype_t;

typedef dsv_dtype_t (*dsv_dtype_unsigned_fn_t)(size_t num_bytes);
typedef dsv_dtype_t (*dsv_dtype_signed_fn_t)(size_t num_bytes);
typedef dsv_dtype_t (*dsv_dtype_float_fn_t)(size_t num_bytes);
typedef dsv_dtype_t (*dsv_dtype_string_fn_t)(size_t max_len);
typedef dsv_dtype_t (*dsv_dtype_category_fn_t)(
  size_t num_bytes, size_t num_cats, char const *cats_labels[num_cats]
);

#endif
