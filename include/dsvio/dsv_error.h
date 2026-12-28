/**
 * @file dsv_error.h
 * @author Pablo Sánchez Troncoso (psantro.github.io)
 * @brief Public error handling types and functions for dsvio.
 * @version 0.1
 * @date 2026-12-28
 *
 * @copyright Copyright (c) 2026
 *
 */
#ifndef DSVIO_DSV_ERROR_H
#define DSVIO_DSV_ERROR_H

#include <stdio.h>

/**
 * @brief Severity of an error.
 */
typedef enum dsv_error_severity dsv_error_severity;

/**
 * @brief Codes identifying dsvio error conditions.
 */
typedef enum dsv_error_code {
  /** @brief The operation completed successfully. */
  DSVIO_SUCCESS = 0,

  /** @brief Input ended before the parser expected it to end. */
  DSVIO_UNEXPECTED_EOF,
  /** @brief An input buffer was unable to hold the requested data. */
  DSVIO_INPUT_BUFFER_OVERFLOW,
  /** @brief The parser encountered an unexpected terminator. */
  DSVIO_UNEXPECTED_TERMINATOR,

  /** @brief The error includes a value from the system @c errno variable. */
  DSVIO_ERRNO_SET
} dsv_error_code;

/**
 * @brief State containing details about a dsvio error.
 */
typedef struct dsv_error dsv_error;

/**
 * @brief Create an error value in its initialized, unset state.
 *
 * @return An initialized error value.
 */
dsv_error dsv_error_init();

/**
 * @brief Reset an error value to its initialized state.
 *
 * @param[in,out] error Error value to reset to its initialized state.
 *                       If @c NULL, no operation is performed.
 */
void dsv_error_clear(dsv_error *error);

/**
 * @brief Write a formatted error message to a stream.
 *
 * @param[in,out] stream Stream that receives the formatted error message.
 *                       Must not be @c NULL.
 * @param[in] error Error value to write.
 *                   Must contain a valid set error.
 * @return Number of characters written, or a negative value if the stream,
 *         error value, or error state is invalid.
 */
int dsv_error_write(FILE *stream, dsv_error const *error);

/**
 * @brief Format an error message into a caller-provided buffer.
 *
 * @param[in] size Size of @p buffer in bytes.
 * @param[out] buffer Buffer that receives the formatted, newline-terminated
 *                    error message.
 * @param[in] error Error value to format.
 *                   Must contain a valid set error.
 * @return Number of characters written, or a negative value if the size,
 *         buffer, error value, or error state is invalid.
 */
int dsv_error_to_string(size_t size, char buffer[size], dsv_error const *error);

/**
 * @brief Get the errno value associated with an error.
 *
 * @param[in] error Error value to inspect.
 * @return Associated @c errno value, or a negative value if @p error is @c NULL
 * .
 */
int dsv_error_get_errno(dsv_error const *error);

/**
 * @brief Get the message associated with an error.
 *
 * @param[in] error Error value to inspect.
 * @return Pointer to the error message, or @c NULL if @p error is @c NULL .
 */
char const *dsv_error_get_message(dsv_error const *error);

#endif /* DSVIO_DSV_ERROR_H */
