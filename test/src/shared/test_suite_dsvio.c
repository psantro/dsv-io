/**
 * @file test_suite_dsvio.c
 * @brief Criterion test suite fixture for the `libdsvio` shared library.
 *
 * Loads `libdsvio` with `dlopen`, resolves `dsv_load_dsvio_api`, and publishes
 * the resulting API through ::dsvio_api for the tests in the `dsvio_test`
 * suite. Everything is torn down after the suite finishes.
 *
 * Layout: configuration, state, documented declarations (from the suite down
 * to the low-level steps), then definitions in the same order.
 */

#ifndef TEST_SUITE_DSVIO_C
#define TEST_SUITE_DSVIO_C

#include <dsvio/dsv.h>
#include <criterion/criterion.h>
#include <dlfcn.h>

/* ======================================================================== */
/* Configuration                                                            */
/* ======================================================================== */

/**
 * @def LIBDSVIO_PATH
 * @brief Path of the library under test.
 *
 * Override with `-DLIBDSVIO_PATH="..."` to test a different build.
 */
#ifndef LIBDSVIO_PATH
#define LIBDSVIO_PATH "bin/libdsvio.so"
#endif

/* ======================================================================== */
/* State                                                                    */
/* ======================================================================== */

/**
 * @brief The loaded dsvio API, defined elsewhere.
 * `NULL` outside of the suite's lifetime.
 */
extern dsv_dsvio_api_t dsvio_api;

/** @brief Path passed to `dlopen`. */
static char const *const libdsvio_path = LIBDSVIO_PATH;

/** @brief Handle returned by `dlopen`, or `NULL` if not loaded. */
static void *libdsvio = NULL;

/* ======================================================================== */
/* Declarations                                                             */
/* ======================================================================== */

/* Suite hooks ------------------------------------------------------------ */

/** @brief `.init` hook: loads the library, then publishes the API. */
static void dsvio_test_suite_setup(void);

/** @brief `.fini` hook: unpublishes the API, then unloads the library. */
static void dsvio_test_suite_teardown(void);

/* API lifecycle ---------------------------------------------------------- */

/**
 * @brief Populate the API and point ::dsvio_api at it.
 *
 * @pre The library is loaded and ::dsvio_api is `NULL`.
 * @post ::dsvio_api points to a populated API with static storage.
 */
static void setup_dsvio_api(void);

/**
 * @brief Reset ::dsvio_api to `NULL`. Nothing needs to be freed.
 *
 * @pre ::dsvio_api is not `NULL`.
 */
static void teardown_dsvio_api(void);

/* Shared library lifecycle ----------------------------------------------- */

/**
 * @brief Open ::libdsvio_path and store the handle in ::libdsvio.
 *
 * Aborts the test with the `dlerror()` message on failure.
 *
 * @pre The library is not loaded.
 */
static void load_libdsvio(void);

/**
 * @brief Close the library and reset ::libdsvio to `NULL`.
 *
 * @pre The library is loaded.
 */
static void unload_libdsvio(void);

/**
 * @brief Resolve `dsv_load_dsvio_api` in the loaded library.
 *
 * Aborts the test if the symbol cannot be resolved.
 *
 * @pre The library is loaded.
 * @return A non-`NULL` pointer to the loader function.
 */
static dsv_load_dsvio_api_fn_t find_api_loader(void);

/* ======================================================================== */
/* Test suite                                                               */
/* ======================================================================== */

/** @brief Suite whose tests run with ::dsvio_api available. */
TestSuite(
  dsvio_test, .init = dsvio_test_suite_setup, .fini = dsvio_test_suite_teardown
);

/* ======================================================================== */
/* Definitions                                                              */
/* ======================================================================== */

/* Suite hooks ------------------------------------------------------------ */

static void dsvio_test_suite_setup(void) {
  load_libdsvio();
  setup_dsvio_api();
}

static void dsvio_test_suite_teardown(void) {
  teardown_dsvio_api();
  unload_libdsvio();
}

/* API lifecycle ---------------------------------------------------------- */

static void setup_dsvio_api(void) {
  static struct dsv_dsvio_api internal_dsvio_api;

  cr_assert_not_null(libdsvio, "libdsvio is not loaded");
  cr_assert_null(dsvio_api, "dsvio_api is already published");

  dsv_load_dsvio_api_fn_t load_api = find_api_loader();
  char const *error = load_api(libdsvio, &internal_dsvio_api);
  cr_assert_null(error, "failed to populate the dsvio API: %s", error);

  dsvio_api = &internal_dsvio_api;
}

static void teardown_dsvio_api(void) {
  cr_expect_not_null(
    dsvio_api,
    "dsvio_api was never set up or already torn down"
  );

  dsvio_api = NULL;
}

/* Shared library lifecycle ----------------------------------------------- */

static void load_libdsvio(void) {
  cr_assert_null(libdsvio, "libdsvio is already loaded");

  dlerror(); /* clear any stale error */
  libdsvio = dlopen(libdsvio_path, RTLD_NOW | RTLD_LOCAL);
  char const *error = dlerror();

  cr_assert_not_null(
    libdsvio,
    "dlopen failed for '%s': %s",
    libdsvio_path,
    error != NULL ? error : "no dlerror() message"
  );
}

static void unload_libdsvio(void) {
  cr_assert_not_null(libdsvio, "libdsvio is not loaded");

  int status = dlclose(libdsvio);
  libdsvio = NULL;

  cr_expect_eq(
    status,
    0,
    "dlclose failed for '%s': returned %d",
    libdsvio_path,
    status
  );
}

static dsv_load_dsvio_api_fn_t find_api_loader(void) {
  dlerror(); /* clear any stale error */
  dsv_load_dsvio_api_fn_t load_api =
    (dsv_load_dsvio_api_fn_t)dlsym(libdsvio, "dsv_load_dsvio_api");
  char const *error = dlerror();

  cr_assert_null(
    error,
    "dlsym failed for `dsv_load_dsvio_api` in '%s': %s",
    libdsvio_path,
    error
  );
  cr_assert_neq(load_api, NULL, "`dsv_load_dsvio_api` resolved to NULL");

  return load_api;
}

#endif /* TEST_SUITE_DSVIO_C */
