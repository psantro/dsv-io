/**
 * @file dsv_error.h
 * @brief Internal declarations and state for dsvio error handling.
 * @copyright Copyright (c) 2026
 */

#ifndef DSV_ERROR_H
#define DSV_ERROR_H

#include "dsvio/dsv_error.h"
#include <stdbool.h>


enum dsv_error_severity {
  /** @brief The error state represents a warning. */
  DSVIO_SEVERITY_WARNING = 0,
  /** @brief The error state represents an error. */
  DSVIO_SEVERITY_ERROR = 1,

  /** @brief No severity has been assigned. */
  DSVIO_SEVERITY_UNSET
};

/**
 * @brief Internal storage for an error and its source location.
 */
struct dsv_error {
  /** @brief @c true when an error has been set. */
  bool is_error_set;

  /** @brief System @c errno value associated with the error, or zero. */
  int errno_code;

  /** @brief Name of the source file that set the error. */
  char const *source_file_name;
  /** @brief Name of the source function that set the error. */
  char const *source_file_function_name;
  /** @brief Source line number that set the error. */
  unsigned int source_file_line_number;
  /** @brief Severity assigned to the error. */
  dsv_error_severity severity_code;
  /** @brief Human-readable error message. */
  char const *message;
};

#endif /* DSV_ERROR_H */
