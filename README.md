# Cplat
Cplat is a wrapper library which bundles platform specific APIs into a common one.
The current API is subject to breaking changes. The API will be stable and (for the most part) backwards
compatible in the first major version.

# Building
Cplat can be built like any other CMake project. However, some CMake definitions are
required for most functionality to work.

Cplat supports having multiple windowing platforms in a single binary. This is mainly to
enable programs to work on both X11 and Wayland systems under Linux.

For each platform support, the following CMake definition must be added:
`-DCPLAT_HAS_<platform>`

Currently the `X11` platform is the only platform supported, but the API is kept open for more backends. 

The `USE_ASAN` and `USE_UBSAN` definitions control whether address and undefined behavior sanitisation is enabled respectively.
In order to use these definitions, a compiler which supports flags such as `-fsanitize=address` or `-fsanitize=undefined`
and can link against `asan` or `ubsan` must be used.

```bash
# Build Cplat for X11
cmake -S . -B build -DCPLAT_HAS_X11=YES
cmake --build build

# Build Cplat for X11 with sanitisers
cmake -S . -B build -DCPLAT_HAS_X11=YES -DUSE_ASAN=YES -DUSE_UBSAN=YES
cmake --build build
```
