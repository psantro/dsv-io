#ifndef DSV_H
#define DSV_H

#include "dsv_data_type.h"
#include "dsv_reader.h"
#include "dsv_writer.h"

typedef struct dsv_data_type_api {
  dsv_dtype_unsigned_fn_t create_unsigned;
  dsv_dtype_signed_fn_t create_signed;
  dsv_dtype_float_fn_t create_float;
  dsv_dtype_string_fn_t create_string;
  dsv_dtype_category_fn_t create_category;
} const *dsv_data_type_api_t;

typedef struct dsv_reader_api {
  dsv_reader_read_header_fn_t read_header;
  dsv_reader_read_contents_fn_t read_contents;
  dsv_reader_is_status_ok_fn_t is_status_ok;
  dsv_reader_get_error_msg_fn_t get_error_msg;
} const *dsv_reader_api_t;

typedef struct dsv_writer_api {

} const *dsv_writer_api_t;

typedef struct dsv_dsvio_api {
  struct dsv_data_type_api data_types;
  struct dsv_reader_api reader;
  struct dsv_writer_api writer;
} const *dsv_dsvio_api_t;

typedef char const *(*dsv_load_data_type_api_fn_t)(
  void *library_handle, struct dsv_data_type_api *data_type_api
);

typedef char const *(*dsv_load_reader_api_fn_t)(
  void *library_handle, struct dsv_reader_api *reader_api
);

typedef char const *(*dsv_load_writer_api_fn_t)(
  void *library_handle, struct dsv_writer_api *writer_api
);

typedef char const *(*dsv_load_dsvio_api_fn_t)(
  void *library_handle, struct dsv_dsvio_api *api
);

#endif
