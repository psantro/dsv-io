#ifndef DSV_READER_H
#define DSV_READER_H

#include "dsv_data_type.h"
#include <stdio.h>

typedef enum dsv_reader_status {
  DSV_READER_STATUS_OK,
  DSV_READER_STATUS_ERROR_BAD_CONFIG,
  DSV_READER_STATUS_ERROR_EMPTY_FIELD,
  DSV_READER_STATUS_ERROR_MALFORMED_LINE,
  DSV_READER_STATUS_ERROR_OTHER
} dsv_reader_status_t;

typedef enum dsv_reader_error_handler {
  DSV_READER_HANDLER_FAIL,
  DSV_READER_HANDLER_SKIP_LINE,
  DSV_READER_HANDLER_FALLBACK_TO_DEFAULT_VALUE,
} dsv_reader_error_handler_t;

typedef struct dsv_reader_config {
  char eoc;
  char eol;
  bool skip_leading_whitespace;
  bool skip_trailing_whitespace;
  dsv_reader_error_handler_t when_empty_field;
  dsv_reader_error_handler_t when_malformed_line;
} dsv_reader_config_t;

typedef struct dsv_reader_cols_meta {
  char const **cols_names;
  size_t const *cols_idxs;
  dsv_dtype_t *cols_dtypes;
} dsv_reader_cols_meta_t;

typedef struct dsv_reader {
  dsv_reader_status_t status;
  dsv_reader_config_t config;
  dsv_reader_cols_meta_t cols_meta;
  void *const *cols_data;
  size_t max_rows;
} dsv_reader_t;

typedef size_t (*dsv_read_header_t)(dsv_reader_t *reader, FILE *file);

typedef size_t (*dsv_read_contents_t)(dsv_reader_t *reader, FILE *file);

typedef bool (*dsv_reader_is_status_ok_t)(dsv_reader_t const *reader);

typedef char const *(*dsv_reader_get_errmsg_t)(dsv_reader_t const *reader);

#endif /* DSV_READER_H */
