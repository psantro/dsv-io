#include <dsvio/dsv_reader.h>

size_t dsv_reader_read_header(dsv_reader_t *reader, FILE *file) {
  reader->status = DSV_READER_STATUS_ERROR_OTHER;

  if (reader->cols_meta.cols_names != NULL) {
    // check if dsv header matches col names
    reader->status = DSV_READER_STATUS_OK;
    return 1;
  }

  if (reader->cols_meta.cols_idxs != NULL) {
    // just consume the header
    reader->status = DSV_READER_STATUS_OK;
    return 1;
  }


  (void)reader;
  (void)file;
  reader->status = DSV_READER_STATUS_ERROR_OTHER;
  return 0;
}

size_t dsv_reader_read_contents(dsv_reader_t *reader, FILE *file) {
  (void)reader;
  (void)file;
  size_t rows_read = 0;
  return rows_read;
}

char const *dsv_reader_error(dsv_reader_t const *reader) {
  switch (reader->status) {
  case DSV_READER_STATUS_OK:
    return NULL;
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
