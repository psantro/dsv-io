#include "dsv_reader.h"
#include <stddef.h>

size_t dsv_reader_read_header(dsv_reader_t *reader, FILE *file) {
  (void)reader;
  (void)file;
  return 0;
}

size_t dsv_reader_read_contents(dsv_reader_t *reader, FILE *file) {
  (void)reader;
  (void)file;
  size_t rows_read = 0;
  return rows_read;
}

bool dsv_reader_is_status_ok(dsv_reader_t const *reader) {
  return reader->status == DSV_READER_STATUS_OK;
}

char const *dsv_reader_get_error_msg(dsv_reader_t const *reader) {
  switch (reader->status) {
  case DSV_READER_STATUS_OK:
    return "";
  case DSV_READER_STATUS_ERROR_BAD_CONFIG:
    return "";
  case DSV_READER_STATUS_ERROR_EMPTY_FIELD:
    return "";
  case DSV_READER_STATUS_ERROR_MALFORMED_LINE:
    return "";
  case DSV_READER_STATUS_ERROR_OTHER:
  default:
    return "";
  }
}
