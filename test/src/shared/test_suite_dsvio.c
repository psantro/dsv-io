/**
 * @file test_suite_dsvio.c
 * @brief Criterion test suite fixture for the `libdsvio` shared library.
 *
 * Loads `libdsvio` at runtime with `dlopen`, resolves the
 * `dsv_load_dsvio_api` entry point, populates a `struct dsv_dsvio_api`, and
 * publishes it through the global ::dsvio_api pointer so tests in the
 * `dsvio_test` suite can use it. Everything is torn down again after the
 * suite finishes.
 *
 * The path to the library can be overridden at compile time with
 * `-DLIBDSVIO_PATH="..."`.
 */

#ifndef TEST_SUITE_DSVIO_C
#define TEST_SUITE_DSVIO_C

/* ------------------------------------------------------------------------ */
/* Includes                                                                 */
/* ------------------------------------------------------------------------ */

#include "dsv.h"
#include <criterion/criterion.h>
#include <criterion/internal/assert.h>
#include <dlfcn.h>

/* ------------------------------------------------------------------------ */
/* Configuration                                                            */
/* ------------------------------------------------------------------------ */

/**
 * @def LIBDSVIO_PATH
 * @brief Filesystem path of the `libdsvio` shared library under test.
 *
 * Defaults to `"bin/libdsvio.so"`. Define it on the compiler command line
 * to test a different build of the library.
 */
#ifndef LIBDSVIO_PATH
#define LIBDSVIO_PATH "bin/libdsvio.so"
#endif

/* ------------------------------------------------------------------------ */
/* Shared state                                                             */
/* ------------------------------------------------------------------------ */

/**
 * @brief Global pointer to the loaded dsvio API.
 *
 * Defined elsewhere. It is `NULL` outside of the suite's lifetime, set by
 * setup_dsvio_api() and cleared by teardown_dsvio_api().
 */
extern dsv_dsvio_api_t dsvio_api;
dsv_dsvio_api_t dsvio_api = NULL;

/** @brief Path passed to `dlopen` when loading the library. */
static char const *const libdsvio_path = LIBDSVIO_PATH;

/** @brief Handle returned by `dlopen`, or `NULL` if the library is not loaded.
 */
static void *libdsvio = NULL;

/* ------------------------------------------------------------------------ */
/* Shared library lifecycle                                                 */
/* ------------------------------------------------------------------------ */

/**
 * @brief Open the `libdsvio` shared library.
 *
 * Opens ::libdsvio_path with `RTLD_NOW | RTLD_LOCAL` and stores the handle
 * in ::libdsvio.
 *
 * @pre ::libdsvio is `NULL` (library not already loaded).
 * @pre ::libdsvio_path is not `NULL`.
 * @post ::libdsvio holds a valid handle. If `dlopen` fails, the test is
 *       aborted with the `dlerror()` message.
 */
static void load_libdsvio(void) {
  /* Preconditions */
  cr_assert_eq(
    libdsvio,
    NULL,
    "libdsvio is already loaded (handle %p); unload it before loading it "
    "again",
    libdsvio
  );
  cr_assert_neq(
    libdsvio_path,
    NULL,
    "libdsvio_path is NULL: no library path configured (check LIBDSVIO_PATH)"
  );

  /* Load (dlerror() first, to clear any stale error) */
  dlerror();
  libdsvio = dlopen(libdsvio_path, RTLD_NOW | RTLD_LOCAL);
  char const *error_msg = dlerror();

  /* Postcondition */
  cr_assert_neq(
    libdsvio,
    NULL,
    "dlopen failed to load libdsvio from '%s': %s",
    libdsvio_path,
    error_msg != NULL ? error_msg : "no dlerror() message available"
  );
}

/**
 * @brief Close the `libdsvio` shared library.
 *
 * Calls `dlclose` on ::libdsvio and resets it to `NULL`.
 *
 * @pre ::libdsvio is not `NULL` (library is loaded).
 * @post `dlclose` returned 0 and ::libdsvio is `NULL`.
 */
static void unload_libdsvio(void) {
  /* Precondition */
  cr_assert_neq(
    libdsvio,
    NULL,
    "cannot unload libdsvio: no library handle (never loaded, or already "
    "unloaded)"
  );

  /* Unload */
  int dlclose_code = dlclose(libdsvio);
  libdsvio = NULL;

  /* Postcondition */
  cr_expect_eq(
    dlclose_code,
    0,
    "dlclose failed for libdsvio ('%s'): returned %d instead of 0",
    libdsvio_path,
    dlclose_code
  );
}

/* ------------------------------------------------------------------------ */
/* API lifecycle                                                            */
/* ------------------------------------------------------------------------ */

/**
 * @brief Build the dsvio API and publish it via ::dsvio_api.
 *
 * Resolves `dsv_load_dsvio_api` from ::libdsvio, calls it to fill a static
 * `struct dsv_dsvio_api`, and points ::dsvio_api at that structure.
 *
 * @pre ::libdsvio is loaded (see load_libdsvio()).
 * @pre ::dsvio_api is `NULL`.
 * @post ::dsvio_api points to a populated API.
 */
static void setup_dsvio_api(void) {
  static struct dsv_dsvio_api internal_dsvio_api;

  /* Preconditions */
  cr_assert_neq(
    libdsvio,
    NULL,
    "libdsvio is not loaded: load_libdsvio() must run before "
    "setup_dsvio_api()"
  );
  cr_assert_eq(
    dsvio_api,
    NULL,
    "dsvio_api is already published (%p); teardown_dsvio_api() was not "
    "called after the previous setup",
    (void *)dsvio_api
  );

  /* Look up the loader function (dlerror() first, to clear any stale error) */
  dlerror();
  dsv_load_dsvio_api_fn_t load_api =
    (dsv_load_dsvio_api_fn_t)dlsym(libdsvio, "dsv_load_dsvio_api");
  char const *dlsym_error_msg = dlerror();

  cr_assert_eq(
    dlsym_error_msg,
    NULL,
    "dlsym could not resolve `dsv_load_dsvio_api` in '%s': %s",
    libdsvio_path,
    dlsym_error_msg
  );
  cr_assert_neq(
    load_api,
    NULL,
    "`dsv_load_dsvio_api` in '%s' resolved to a NULL function pointer",
    libdsvio_path
  );

  /* Populate the API */
  char const *load_error = load_api(libdsvio, &internal_dsvio_api);

  cr_assert_eq(
    load_error,
    NULL,
    "`dsv_load_dsvio_api` failed to populate the dsvio API: %s",
    load_error
  );

  /* Publish it */
  dsvio_api = &internal_dsvio_api;

  /* Postcondition */
  cr_assert_eq(
    dsvio_api,
    &internal_dsvio_api,
    "dsvio_api was not published: expected %p, found %p",
    (void *)&internal_dsvio_api,
    (void *)dsvio_api
  );
}

/**
 * @brief Unpublish the dsvio API.
 *
 * @pre ::dsvio_api is not `NULL`.
 * @post ::dsvio_api is `NULL`.
 *
 * @note The underlying storage is a function-local static in
 *       setup_dsvio_api(), so nothing is freed here.
 */
static void teardown_dsvio_api(void) {
  /* Precondition */
  cr_expect_neq(
    dsvio_api,
    NULL,
    "dsvio_api is NULL: the API was never set up, or was already torn down"
  );

  /* Unpublish */
  dsvio_api = NULL;

  /* Postcondition */
  cr_expect_eq(
    dsvio_api,
    NULL,
    "dsvio_api is still published (%p) after teardown",
    (void *)dsvio_api
  );
}

/* ------------------------------------------------------------------------ */
/* Suite setup / teardown                                                   */
/* ------------------------------------------------------------------------ */

/**
 * @brief Criterion `.init` hook: prepare the environment for the suite.
 *
 * Runs load_libdsvio() followed by setup_dsvio_api().
 */
static void dsvio_test_suite_setup(void) {
  load_libdsvio();
  setup_dsvio_api();
}

/**
 * @brief Criterion `.fini` hook: release everything acquired in setup.
 *
 * Runs teardown_dsvio_api() followed by unload_libdsvio(), the reverse
 * order of dsvio_test_suite_setup().
 */
static void dsvio_test_suite_teardown(void) {
  teardown_dsvio_api();
  unload_libdsvio();
}

/**
 * @brief Test suite whose tests run with ::dsvio_api available.
 *
 * Uses dsvio_test_suite_setup() as `.init` and dsvio_test_suite_teardown() as
 * `.fini`.
 */
TestSuite(
  dsvio_test, .init = dsvio_test_suite_setup, .fini = dsvio_test_suite_teardown
);

#endif /* TEST_SUITE_DSVIO_C */
