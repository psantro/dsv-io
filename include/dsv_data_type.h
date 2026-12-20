#ifndef DSV_DATA_TYPE_H
#define DSV_DATA_TYPE_H

#include <stddef.h>

typedef struct dsv_dtype const dsv_dtype_t;

typedef dsv_dtype_t (*dsv_dtype_unsigned_fn_t)(size_t num_bytes);
typedef dsv_dtype_t (*dsv_dtype_signed_fn_t)(size_t num_bytes);
typedef dsv_dtype_t (*dsv_dtype_float_fn_t)(size_t num_bytes);
typedef dsv_dtype_t (*dsv_dtype_string_fn_t)(size_t max_len);
typedef dsv_dtype_t (*dsv_dtype_category_fn_t)(
  size_t num_bytes, size_t num_cats, char const *cats_labels
);

/* Compatibility aliases for the former abbreviated function types. */
typedef dsv_dtype_unsigned_fn_t dsv_u_fn_t;
typedef dsv_dtype_signed_fn_t dsv_i_fn_t;
typedef dsv_dtype_float_fn_t dsv_f_fn_t;
typedef dsv_dtype_string_fn_t dsv_str_fn_t;
typedef dsv_dtype_category_fn_t dsv_cat_fn_t;

#endif
