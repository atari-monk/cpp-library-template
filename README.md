# my_library

A reusable C++20 static library template built with CMake.

The project provides a modular structure separating public interfaces,
implementations, examples, and tests.

## Project Structure

```text
my_library/
├── CMakeLists.txt
├── README.md
├── .gitignore
│
├── include/
│   └── my_library/
│       └── example/
│           └── example.hpp
│
├── src/
│   └── example/
│       └── example.cpp
│
├── examples/
│   └── hello_world.cpp
│
└── tests/
    └── test_main.cpp
```

## Technology Stack

- C++20
- CMake 3.20+
- GCC or Clang
- GNU Make or Ninja
- Git

## Prerequisites

Install the required development tools on Ubuntu:

```bash
sudo apt update
sudo apt install build-essential cmake git
```

Alternatively, install Clang:

```bash
sudo apt install clang
```

## Build

### Debug

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
```

### Release

```bash
cmake -S . -B build-release -DCMAKE_BUILD_TYPE=Release
cmake --build build-release
```

### Using Clang

```bash
cmake -S . -B build-clang \
    -DCMAKE_BUILD_TYPE=Debug \
    -DCMAKE_CXX_COMPILER=clang++

cmake --build build-clang
```

## Run Example

After building:

```bash
./build/examples/hello_world
```

Expected output:

```text
Hello from my_library!
```

## Testing

Run automated tests:

```bash
ctest --test-dir build --output-on-failure
```

## Adding Modules

Modules should follow the existing directory structure.

For example, adding a new `math` module:

```text
include/
└── my_library/
    └── math/
        └── math.hpp

src/
└── math/
    └── math.cpp
```

Add implementation files to the existing `my_library` target in
`CMakeLists.txt`.

Public headers are automatically available to consumers through the
library's public include directories.

## Using the Library

Link against the library from another CMake target:

```cmake
target_link_libraries(my_application
    PRIVATE my_library::my_library
)
```

Include its public headers:

```cpp
#include "my_library/example/example.hpp"
```

## Reusing the Template

To create a new library:

1. Copy the project directory.
2. Rename the project directory.
3. Rename the `my_library` namespace and include directory.
4. Update the `project()` declaration in `CMakeLists.txt`.
5. Update the library target and alias.
6. Replace or extend the example module.
7. Update this README.

The resulting project can evolve independently without changing its
fundamental architecture.

## License

Choose and add an appropriate license before distributing your library.
