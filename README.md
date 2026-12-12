# dsv-io
A lightweight C shared library for reading and writing delimited text files (CSV, TSV and other delimiter-separated formats).

## Tests

The test suite uses [Criterion](https://criterion.readthedocs.io/). Each C file in `tests/src/` builds as a separate test executable. Install Criterion and its `pkg-config` metadata, then build and run the test suite:

```sh
make build test-build
make test-run
```

If Valgrind is installed, run the built test executables under it with:

```sh
make test-run-valgrind
```

The initial test verifies that `bin/libdsv-io.so` can be loaded and closed.
