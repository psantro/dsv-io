#include "dsvio/dsv_error.h"

#define DSV_ERROR(error_code, error_msg)                                       \
  case (error_code):                                                           \
    return (error_msg)

char const *dsv_get_error_msg(dsv_ecode_t error_code) {
  switch (error_code) { DSV_ERROR(DSV_SUCCESS, "There is no error"); }
  return "Unknown error";
}

#undef DSV_ERROR
