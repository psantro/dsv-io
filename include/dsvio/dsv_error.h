#ifndef DSVIO_DSV_ERROR_H
#define DSVIO_DSV_ERROR_H

#include <stdio.h>

typedef enum dsv_error_severity dsv_error_severity;

typedef enum dsv_error_code {
  DSVIO_SUCCESS = 0,

  DSVIO_UNEXPECTED_EOF,
  DSVIO_INPUT_BUFFER_OVERFLOW,
  DSVIO_UNEXPECTED_TERMINATOR,

  DSVIO_ERRNO_SET
} dsv_error_code;

typedef struct dsv_error dsv_error;

dsv_error dsv_error_init();

void dsv_error_clear(dsv_error *error);

int dsv_error_write(FILE *stream, dsv_error const *error);

int dsv_error_to_string(size_t size, char buffer[size], dsv_error const *error);

int dsv_error_get_errno(dsv_error const *error);

char const *dsv_error_get_message(dsv_error const *error);

#endif /* DSVIO_DSV_ERROR_H */
