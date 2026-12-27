#ifndef DSVIO_DSV_ERROR_H
#define DSVIO_DSV_ERROR_H

#define DSV_ERROR_MESSAGE_SIZE 256

typedef enum dsv_error_code {
  DSV_SUCCESS = 0,
  DSV_UNEXPECTED_EOF,
  DSV_INPUT_BUFFER_OVERFLOW,
  DSV_UNEXPECTED_TERMINATOR
} dsv_ecode_t;

typedef struct dsv_error {
  enum dsv_error_code code;
  int sys_errno;
  char message[DSV_ERROR_MESSAGE_SIZE];
} dsv_error_t;


char const *dsv_get_error_msg(dsv_ecode_t error_code);

#endif /* DSVIO_DSV_ERROR_H */
