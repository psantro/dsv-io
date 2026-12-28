/**
 * @file dsv_set_error.h
 * @author Pablo Sánchez Troncoso (psantro.github.io)
 * @brief Internal compound-literal macros for constructing dsvio error values.
 * @version 0.1
 * @date 2026-12-28
 * @copyright Copyright (c) 2026
 */
#ifndef DSV_SET_ERROR_H
#define DSV_SET_ERROR_H

#include <errno.h>

#ifndef DSV_SET_ERROR
/**
 * @brief Construct an error value for the current source location.
 * @param[in] error_message Human-readable error message.
 * @return An error value with error severity, a zero @c errno value, and the
 *         current file, function, and line number.
 *
 * @details This macro creates a compound literal of type dsv_error. Its source
 *          location fields are captured at the expansion site.
 */
#define DSV_SET_ERROR(error_message)                                           \
  (dsv_error) {                                                                \
    .is_error_set = true, .errno_code = 0, .source_file_name = __FILE__,       \
    .source_file_function_name = __func__,                                     \
    .source_file_line_number = __LINE__,                                       \
    .severity_code = DSVIO_SEVERITY_ERROR, .message = error_message            \
  }
#endif

#ifndef DSV_SET_ERROR_ERRNO
/**
 * @brief Construct an error value that retains the current system @c errno.
 * @param[in] error_message Human-readable error message.
 * @return An error value with error severity, the current @c errno value, and
 *         the current file, function, and line number.
 *
 * @details This macro creates a compound literal of type dsv_error. The value
 *          of @c errno is read when the macro is expanded and remains stored
 *          in the result for later retrieval.
 */
#define DSV_SET_ERROR_ERRNO(error_message)                                     \
  (dsv_error) {                                                                \
    .is_error_set = true, .errno_code = errno, .source_file_name = __FILE__,   \
    .source_file_function_name = __func__,                                     \
    .source_file_line_number = __LINE__,                                       \
    .severity_code = DSVIO_SEVERITY_ERROR, .message = error_message            \
  }
#endif

#ifndef DSV_SET_WARNING
/**
 * @brief Construct a warning value for the current source location.
 * @param[in] warning_message Human-readable warning message.
 * @return A warning value with warning severity, a zero @c errno value, and
 *         the current file, function, and line number.
 *
 * @details This macro creates a compound literal of type dsv_error. Its source
 *          location fields are captured at the expansion site.
 */
#define DSV_SET_WARNING(warning_message)                                       \
  (dsv_error) {                                                                \
    .is_error_set = true, .errno_code = 0, .source_file_name = __FILE__,       \
    .source_file_function_name = __func__,                                     \
    .source_file_line_number = __LINE__,                                       \
    .severity_code = DSVIO_SEVERITY_WARNING, .message = warning_message        \
  }
#endif

#ifndef DSV_SET_WARNING_ERRNO
/**
 * @brief Construct a warning value that retains the current system @c errno.
 * @param[in] warning_message Human-readable warning message.
 * @return A warning value with warning severity, the current @c errno value,
 *         and the current file, function, and line number.
 *
 * @details This macro creates a compound literal of type dsv_error. The value
 *          of @c errno is read when the macro is expanded and remains stored
 *          in the result for later retrieval.
 */
#define DSV_SET_WARNING_ERRNO(warning_message)                                 \
  (dsv_error) {                                                                \
    .is_error_set = true, .errno_code = errno, .source_file_name = __FILE__,   \
    .source_file_function_name = __func__,                                     \
    .source_file_line_number = __LINE__,                                       \
    .severity_code = DSVIO_SEVERITY_WARNING, .message = warning_message        \
  }
#endif

#endif /* DSV_SET_ERROR_H */
