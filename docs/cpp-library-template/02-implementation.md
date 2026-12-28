## 1. New files

### `CMakeLists.txt` — New file

```cmake
cmake_minimum_required(VERSION 3.20)

project(my_library
    VERSION 1.0.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(my_library STATIC
    src/example/example.cpp
)

add_library(my_library::my_library ALIAS my_library)

target_include_directories(my_library
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)

add_executable(hello_world
    examples/hello_world.cpp
)

target_link_libraries(hello_world
    PRIVATE my_library::my_library
)

set_target_properties(hello_world PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/examples"
)

enable_testing()

add_executable(test_main
    tests/test_main.cpp
)

target_link_libraries(test_main
    PRIVATE my_library::my_library
)

add_test(
    NAME my_library_tests
    COMMAND test_main
)
```

### `include/my_library/example/example.hpp` — New file

```cpp
#pragma once

#include <string_view>

namespace my_library::example
{

std::string_view message();

}
```

### `src/example/example.cpp` — New file

```cpp
#include "my_library/example/example.hpp"

namespace my_library::example
{

std::string_view message()
{
    return "Hello from my_library!";
}

}
```

### `examples/hello_world.cpp` — New file

```cpp
#include <iostream>

#include "my_library/example/example.hpp"

int main()
{
    std::cout << my_library::example::message() << '\n';

    return 0;
}
```

### `tests/test_main.cpp` — New file

```cpp
#include "my_library/example/example.hpp"

int main()
{
    if (my_library::example::message() != "Hello from my_library!")
    {
        return 1;
    }

    return 0;
}
```

### `README.md` — New file

````markdown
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
````

## 2. Modified files

### `../.gitignore` — Modified file

Preserve the existing entries and append:

```gitignore
# Build directories
build/
build-*/
cmake-build-*/

# Compiled binaries
*.exe
*.out
*.app

# Object files
*.o
*.obj

# Static libraries
*.a
*.lib

# Shared libraries
*.so
*.so.*
*.dylib
*.dll

# CMake generated files
CMakeFiles/
CMakeCache.txt
cmake_install.cmake
CTestTestfile.cmake
Makefile

# Temporary files
*.tmp
*.swp
*.swo
*~

# IDE files
.vscode/
.idea/
```

---

## 3. Expected result

The implementation provides:

- One static library containing all modules.
- A public API separated from implementation files.
- A C++20 configuration.
- GCC and Clang compatibility.
- A standalone Hello World executable.
- An automated test executable.
- CTest integration.
- Debug and Release build configurations.
- Incremental compilation through CMake.

**Verification commands:**

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug

cmake --build build

./build/examples/hello_world

ctest --test-dir build --output-on-failure
```

Expected test result:

```text
100% tests passed, 0 tests failed out of 1
```

The template uses no external dependencies or testing frameworks.

## Notes

- Before Verification commands install cmake:

```bash
sudo snap install cmake --classic
```
