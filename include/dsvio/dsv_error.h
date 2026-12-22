#ifndef DSV_ERROR_H
#define DSV_ERROR_H

typedef enum dsv_error_code { DSV_SUCCESS = 0 } dsv_ecode_t;

char const *dsv_get_error_msg(dsv_ecode_t error_code);

#endif /* DSV_ERROR_H */
