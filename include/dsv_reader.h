#ifndef DSV_READER_H
#define DSV_READER_H

#include "dsv_data_type.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

enum dsv_reader_status {
  DSV_READER_STATUS_OK,
  DSV_READER_STATUS_ERROR_BAD_CONFIG,
  DSV_READER_STATUS_ERROR_EMPTY_FIELD,
  DSV_READER_STATUS_ERROR_MALFORMED_LINE,
  DSV_READER_STATUS_ERROR_OTHER
};

enum dsv_reader_error_handler {
  DSV_READER_HANDLER_FAIL,
  DSV_READER_HANDLER_SKIP_LINE,
  DSV_READER_HANDLER_FALLBACK_TO_DEFAULT_VALUE,
};

struct dsv_reader_config {
  char eoc;
  char eol;
  bool skip_leading_whitespace;
  bool skip_trailing_whitespace;
  enum dsv_reader_error_handler when_empty_field;
  enum dsv_reader_error_handler when_malformed_line;
};

struct dsv_reader_cols_meta {
  char const **cols_names;
  size_t const *cols_idxs;
  dsv_dtype_t *cols_dtypes;
};

typedef struct dsv_reader {
  enum dsv_reader_status status;
  struct dsv_reader_config config;
  struct dsv_reader_cols_meta cols_meta;
  void *const *cols_data;
  size_t max_rows;
} dsv_reader_t;

typedef size_t (*dsv_reader_read_header_fn_t)(
  dsv_reader_t *reader, FILE *file
);
typedef size_t (*dsv_reader_read_contents_fn_t)(
  dsv_reader_t *reader, FILE *file
);
typedef bool (*dsv_reader_is_status_ok_fn_t)(dsv_reader_t const *reader);
typedef char const *(*dsv_reader_get_error_msg_fn_t)(
  dsv_reader_t const *reader
);

/* Compatibility aliases for the former function type names. */
typedef dsv_reader_read_header_fn_t dsv_read_header_t;
typedef dsv_reader_read_contents_fn_t dsv_read_contents_t;
typedef dsv_reader_is_status_ok_fn_t dsv_reader_is_status_ok_t;
typedef dsv_reader_get_error_msg_fn_t dsv_reader_get_errmsg_t;

#endif /* DSV_READER_H */
