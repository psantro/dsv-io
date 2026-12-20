#include "dsv.h"
#include <dlfcn.h>
#include <stdio.h>

/*
 * Load symbol `name` from `lib` into `dest`, casting it to `type`.
 * Returns the dlerror() message from the enclosing function on failure.
 * dlerror() is cleared first so a stale error is never reported, and
 * success is judged by dlerror() itself rather than by a NULL result.
 */
#define DSV_LOAD_SYMBOL(lib, dest, type, name)                                 \
  {                                                                            \
    char const *err_;                                                          \
    dlerror();                                                                 \
    (dest) = (type)dlsym((lib), (name));                                       \
    err_ = dlerror();                                                          \
    if (err_ != NULL) {                                                        \
      return err_;                                                             \
    }                                                                          \
  }

char const *dsv_load_data_type_api(
  void *library_handle, struct dsv_data_type_api *data_type_api
) {
  DSV_LOAD_SYMBOL(
    library_handle,
    data_type_api->create_unsigned,
    dsv_dtype_unsigned_fn_t,
    "dsv_dtype_create_unsigned"
  );
  DSV_LOAD_SYMBOL(
    library_handle,
    data_type_api->create_signed,
    dsv_dtype_signed_fn_t,
    "dsv_dtype_create_signed"
  );
  DSV_LOAD_SYMBOL(
    library_handle,
    data_type_api->create_float,
    dsv_dtype_float_fn_t,
    "dsv_dtype_create_float"
  );
  DSV_LOAD_SYMBOL(
    library_handle,
    data_type_api->create_string,
    dsv_dtype_string_fn_t,
    "dsv_dtype_create_string"
  );
  DSV_LOAD_SYMBOL(
    library_handle,
    data_type_api->create_category,
    dsv_dtype_category_fn_t,
    "dsv_dtype_create_category"
  );

  return NULL;
}

char const *
dsv_load_reader_api(void *library_handle, struct dsv_reader_api *reader_api) {
  DSV_LOAD_SYMBOL(
    library_handle,
    reader_api->read_header,
    dsv_reader_read_header_fn_t,
    "dsv_reader_read_header"
  );
  DSV_LOAD_SYMBOL(
    library_handle,
    reader_api->read_contents,
    dsv_reader_read_contents_fn_t,
    "dsv_reader_read_contents"
  );
  DSV_LOAD_SYMBOL(
    library_handle,
    reader_api->is_status_ok,
    dsv_reader_is_status_ok_fn_t,
    "dsv_reader_is_status_ok"
  );
  DSV_LOAD_SYMBOL(
    library_handle,
    reader_api->get_error_msg,
    dsv_reader_get_error_msg_fn_t,
    "dsv_reader_get_error_msg"
  );

  return NULL;
}

char const *
dsv_load_writer_api(void *library_handle, struct dsv_writer_api *writer_api) {
  (void)library_handle;
  (void)writer_api;
  return NULL;
}

char const *
dsv_load_dsvio_api(void *library_handle, struct dsv_dsvio_api *api) {
  char const *error_msg;

  error_msg = dsv_load_data_type_api(library_handle, &api->data_types);
  if (error_msg != NULL) {
    return error_msg;
  }

  error_msg = dsv_load_reader_api(library_handle, &api->reader);
  if (error_msg != NULL) {
    return error_msg;
  }

  error_msg = dsv_load_writer_api(library_handle, &api->writer);
  if (error_msg != NULL) {
    return error_msg;
  }

  return NULL;
}

/* Compatibility entry point for existing dynamic-library consumers. */
char const *dsv_load_api(void *library_handle, struct dsv_dsvio_api *api) {
  return dsv_load_dsvio_api(library_handle, api);
}

#undef DSV_LOAD_SYMBOL
