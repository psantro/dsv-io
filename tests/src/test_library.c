#include <criterion/criterion.h>
#include <dlfcn.h>

Test(library, loads_shared_object) {
  char const *library_path = "bin/libdsvio.so";
  void *library = dlopen(library_path, RTLD_NOW | RTLD_LOCAL);
  char const *error = library == NULL ? dlerror() : NULL;

  cr_assert(library != NULL, "Could not load %s: %s", library_path,
            error != NULL ? error : "unknown dynamic loader error");
  cr_assert_eq(dlclose(library), 0, "Could not close the shared library");
}
