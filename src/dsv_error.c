/**
 * @file dsv_error.c
 * @author Pablo Sánchez Troncoso (psantro.github.io)
 * @brief Implementation of dsvio error state and formatting operations.
 * @version 0.1
 * @date 2026-12-28
 *
 * @copyright Copyright (c) 2026
 *
 */
#include "dsv_error.h"
#include <assert.h>
#include <stdio.h>

/** @brief Format string used for rendered dsvio error messages. */
#ifndef DSV_ERROR_FORMAT
#define DSV_ERROR_FORMAT "%s:%u: %s: %s: %s"
#endif /* DSV_ERROR_FORMAT */

/**
 * @brief Check whether an error value contains a complete set error.
 *
 * @param[in] error Error value to validate.
 * @return @c true if all required error fields are valid; @c false otherwise.
 */
static bool validate_error(dsv_error const *error);

/**
 * @brief Get the text label for an error severity.
 *
 * @param[in] severity Severity value to convert.
 * @return Severity label, or @c NULL for an unset severity.
 */
static char const *get_severity_message(dsv_error_severity severity);

dsv_error dsv_error_init() {
  return (dsv_error){
    .is_error_set = false,
    .errno_code = 0,
    .source_file_name = NULL,
    .source_file_function_name = NULL,
    .source_file_line_number = 0,
    .severity_code = DSVIO_SEVERITY_UNSET,
    .message = NULL
  };
}

void dsv_error_clear(dsv_error *error) {

#ifndef DSVIO_DISABLE_API_VALIDATION
  bool is_error_non_null = (error != NULL);
  if (!is_error_non_null)
    return;
#endif

  *error = dsv_error_init();
}

int dsv_error_write(FILE *stream, dsv_error const *error) {

#ifndef DSVIO_DISABLE_API_VALIDATION
  bool is_stream_non_null = (stream != NULL);
  if (!is_stream_non_null)
    return -1;

  bool is_error_non_null = (error != NULL);
  if (!is_error_non_null)
    return -1;

  bool is_error_valid = validate_error(error);
  if (!is_error_valid)
    return -1;
#endif

  char const *error_severity_message =
    get_severity_message(error->severity_code);

  assert(error_severity_message != NULL);

  return fprintf(
    stream,
    DSV_ERROR_FORMAT ".\n",
    error->source_file_name,
    error->source_file_line_number,
    error_severity_message,
    error->source_file_function_name,
    error->message
  );
}

int dsv_error_to_string(
  size_t size, char buffer[size], dsv_error const *error
) {

#ifndef DSVIO_DISABLE_API_VALIDATION
  bool is_size_positive = (size > 0);
  if (!is_size_positive)
    return -1;

  bool is_buffer_non_null = (buffer != NULL);
  if (!is_buffer_non_null)
    return -1;

  bool is_error_non_null = (error != NULL);
  if (!is_error_non_null)
    return -1;

  bool is_error_valid = validate_error(error);
  if (!is_error_valid)
    return -1;
#endif

  size_t max_length = size - 1;
  char const *error_severity_message =
    get_severity_message(error->severity_code);

  assert(error_severity_message != NULL);

  return snprintf(
    buffer,
    max_length,
    DSV_ERROR_FORMAT ".\n",
    error->source_file_name,
    error->source_file_line_number,
    error_severity_message,
    error->source_file_function_name,
    error->message
  );
}

int dsv_error_get_errno(dsv_error const *error) {

#ifndef DSVIO_DISABLE_API_VALIDATION
  bool is_error_non_null = (error != NULL);
  if (!is_error_non_null)
    return -1;
#endif

  return error->errno_code;
}

char const *dsv_error_get_message(dsv_error const *error) {

#ifndef DSVIO_DISABLE_API_VALIDATION
  bool is_error_non_null = (error != NULL);
  if (!is_error_non_null)
    return NULL;
#endif

  return error->message;
}

static bool validate_error(dsv_error const *error) {

  bool is_error_set = (error->is_error_set == true);
  if (!is_error_set)
    return false;

  bool is_file_name_non_null = (error->source_file_name != NULL);
  if (!is_file_name_non_null)
    return false;

  bool is_line_number_positive = (error->source_file_line_number > 0);
  if (!is_line_number_positive)
    return false;

  bool is_function_name_non_null = (error->source_file_function_name != NULL);
  if (!is_function_name_non_null)
    return false;

  bool is_severity_a_warning = (error->severity_code == DSVIO_SEVERITY_WARNING);
  bool is_severity_an_error = (error->severity_code == DSVIO_SEVERITY_ERROR);
  bool is_severity_valid = (is_severity_a_warning || is_severity_an_error);
  if (!is_severity_valid)
    return false;

  bool is_message_non_null = (error->message != NULL);
  if (!is_message_non_null)
    return false;

  return true;
}

static char const *get_severity_message(dsv_error_severity severity) {
  switch (severity) {
  case DSVIO_SEVERITY_WARNING:
    return "warning";
  case DSVIO_SEVERITY_ERROR:
    return "error";
  case DSVIO_SEVERITY_UNSET:
    return NULL;
  }
}

#undef DSV_ERROR_FORMAT
