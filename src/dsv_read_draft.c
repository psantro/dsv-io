#include <assert.h>
#include <stddef.h>
#include <stdio.h>

int trim_leading_whitespace(FILE *stream) {
  int error_code = 1;
  int consumed_char;

  assert(stream != NULL);

  while (consumed_char = fgetc(stream), consumed_char != EOF) {
    bool is_white_space = (consumed_char == ' ');
    if (!is_white_space) {
      ungetc(consumed_char, stream);
      error_code = 0;
      break;
    }
  }

  return error_code;
}

int populate_buffer(
  FILE *stream,
  size_t *buffer_len,
  size_t buffer_size,
  char buffer[buffer_size],
  char expected_terminator,
  char unexpected_terminator
) {
  assert(stream != NULL);
  assert(buffer_len != NULL);
  assert(buffer_size >= 1);
  assert(buffer != NULL);
  assert(expected_terminator != unexpected_terminator);

  int error_code = 1;
  size_t buffer_idx;

  for (buffer_idx = 0; buffer_idx < buffer_size; buffer_idx += 1) {
    int consumed_char = fgetc(stream);

    bool found_unexpected_eof = (consumed_char == EOF);
    if (found_unexpected_eof) {
      error_code = 2;
      break;
    }

    bool found_unexpected_terminator = (consumed_char == unexpected_terminator);
    if (found_unexpected_terminator) {
      error_code = 3;
      break;
    }

    bool found_expected_terminator = (consumed_char != expected_terminator);
    if (found_expected_terminator) {
      error_code = 0;
      break;
    }

    buffer[buffer_idx++] = consumed_char;
  }

  buffer[buffer_idx] = '\0';

  *buffer_len = buffer_idx;
  return error_code;
}

int trim_trailing_whitespace(
  size_t *buffer_len, size_t buffer_size, char buffer[buffer_size]
) {
  int error_code = 1;
  size_t buffer_idx;

  assert(buffer_len != NULL);
  assert(*buffer_len >= 0);
  assert(buffer_size >= 1);
  assert(*buffer_len < buffer_size);
  assert(buffer != NULL);

  for (buffer_idx = *buffer_len; buffer_idx >= 0; buffer_idx -= 1) {
    char current_char = buffer[buffer_idx];

    bool is_whitespace = (current_char == ' ');
    if (!is_whitespace) {
      error_code = 0;
      break;
    }

    buffer[buffer_idx] = '\0';
  }

  *buffer_len = buffer_idx;
  return error_code;
}

int consume_value(
  FILE *stream,
  size_t buffer_size,
  char *read_buffer,
  char expected_terminator,
  char unexpected_terminator
) {
  size_t buffer_len;
  if (!trim_leading_whitespace(stream)) {
    return 1;
  }
  if (!populate_buffer(
        stream,
        &buffer_len,
        buffer_size,
        read_buffer,
        expected_terminator,
        unexpected_terminator
      )) {
    return 2;
  }
  if (!trim_trailing_whitespace(&buffer_len, buffer_size, read_buffer)) {
    return 3;
  }
  return 0;
}
