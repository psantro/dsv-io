#include <criterion/criterion.h>
#include <dlfcn.h>

Test(library, loads_shared_object) {
  void *library = dlopen("bin/libdsvio.so", RTLD_NOW | RTLD_LOCAL);
  const char *error = library == NULL ? dlerror() : NULL;

  cr_assert(library != NULL, "Could not load bin/libdsvio.so: %s",
            error != NULL ? error : "unknown dynamic loader error");
  cr_assert_eq(dlclose(library), 0, "Could not close the shared library");
}
