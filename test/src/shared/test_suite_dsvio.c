#ifndef TEST_SUITE_DSVIO_C
#define TEST_SUITE_DSVIO_C

#include <criterion/criterion.h>
#include <dlfcn.h>
#include <stdbool.h>

void *libdsvio = NULL;

static bool libdsvio_is_loaded(void const *libdsvio) {
  return libdsvio != NULL;
}

static char const *process_dlerror_error_msg(char const *error_msg) {
  return (error_msg != NULL) ? error_msg : "unknown dynamic loader error";
}

static int libdsvio_is_closed(int dlclose_code) {
  return dlclose_code == 0;
}

static void dsvio_suite_setup(void) {
  char const *libdsvio_path = "bin/libdsvio.so";
  void *lib = dlopen(libdsvio_path, RTLD_NOW | RTLD_LOCAL);
  char const *error_msg = dlerror();

  cr_assert(
    libdsvio_is_loaded(lib),
    "%s: %s",
    libdsvio_path,
    process_dlerror_error_msg(error_msg)
  );

  libdsvio = lib;
}

static void dsvio_suite_teardown(void) {
  int dlclose_code = dlclose(libdsvio);

  cr_assert(
    libdsvio_is_closed(dlclose_code),
    "Could not close the shared library"
  );

  libdsvio = NULL;
}

TestSuite(dsvio_tests, .init = dsvio_suite_setup, .fini = dsvio_suite_teardown);

#endif /* TEST_SUITE_DSVIO_C */
