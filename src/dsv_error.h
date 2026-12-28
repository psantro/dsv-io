#ifndef DSV_ERROR_H
#define DSV_ERROR_H

#include "dsvio/dsv_error.h"

enum dsv_error_severity {
  DSVIO_SEVERITY_WARNING = 0,
  DSVIO_SEVERITY_ERROR = 1,

  DSVIO_SEVERITY_UNSET
};

struct dsv_error {
  bool is_error_set;

  int errno_code;

  char const *source_file_name;
  char const *source_file_function_name;
  unsigned int source_file_line_number;
  dsv_error_severity severity_code;
  char const *message;
};

#endif /* DSV_ERROR_H */
