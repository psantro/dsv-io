#ifndef DSV_SET_ERROR
#define DSV_SET_ERROR(error_message)                                           \
  (dsv_error) {                                                                \
    .is_error_set = true, .errno_code = 0, .source_file_name = __FILE__,       \
    .source_file_function_name = __func__, .source_file_number = __LINE__,     \
    .severity_code = DSVIO_SEVERITY_ERROR, .message = error_message            \
  }
#endif

#ifndef DSV_SET_WARNING
#define DSV_SET_WARNING(warning_message)                                       \
  (dsv_error) {                                                                \
    .is_error_set = true, .errno_code = 0, .source_file_name = __FILE__,       \
    .source_file_function_name = __func__, .source_file_number = __LINE__,     \
    .severity_code = DSVIO_SEVERITY_WARNING, .message = warning_message        \
  }
#endif
