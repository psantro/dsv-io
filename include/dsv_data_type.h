#ifndef DSV_DATA_TYPE_H
#define DSV_DATA_TYPE_H

#include <stddef.h>

typedef struct dsv_dtype const dsv_dtype_t;

typedef dsv_dtype_t (*dsv_u_t)(size_t num_bytes);

typedef dsv_dtype_t (*dsv_i_t)(size_t num_bytes);

typedef dsv_dtype_t (*dsv_f_t)(size_t num_bytes);

typedef dsv_dtype_t (*dsv_str_t)(size_t max_len);

typedef dsv_dtype_t (*dsv_cat_t)(
  size_t num_bytes, size_t num_cats, char const *cats_labels
);

#endif
