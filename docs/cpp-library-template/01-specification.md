# C++ Library Template — Feature Specification

## 1. Objective

Create a reusable C++ library project template that can be copied, renamed, and adapted for future projects.

The template should establish a clean, scalable, and modular architecture suitable for projects ranging from small utility libraries to larger systems such as game engines and 3D rendering engines.

The initial implementation should demonstrate the project structure and build configuration without introducing unnecessary complexity.

## 2. Technology Stack

- **Language:** C++20
- **Build System:** CMake
- **Compiler:** GCC (primary), with support for Clang where possible.
- **Platform:** Linux (Ubuntu).
- **IDE:** Visual Studio Code.

## 3. Project Structure

Use a clean, modular directory structure that separates public interfaces, implementations, examples, and tests.

```text
cpp-library-template/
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

### Directory Responsibilities

- **include/** — Contains public headers exposing the library's API.
- **src/** — Contains implementation files organized into corresponding modules.
- **examples/** — Contains standalone applications demonstrating library usage.
- **tests/** — Contains automated tests for library functionality.

### Architectural Principles

- Organize functionality into independent, logically grouped modules.
- Each module may contain multiple headers and implementation files.
- Keep public interfaces separate from implementation details.
- Maintain consistent naming and directory conventions.
- Avoid unnecessary abstractions and dependencies.
- Design the architecture to accommodate future modules without restructuring the project.

The initial `example` module serves only as a demonstration of the architecture.

## 4. Library

Build a static C++ library.

The library must:

- Expose its public API through the `include/` directory.
- Keep implementation details in the `src/` directory.
- Support multiple independent modules.
- Use C++20.
- Provide appropriate include directories through CMake.
- Be consumable by other CMake projects through `target_link_libraries()`.

The library should be structured as a single distributable library containing multiple modules, rather than treating individual source/header pairs as separate libraries.

## 5. Example Application

Provide a standalone Hello World application demonstrating how to consume the library.

Requirements:

- Located in `examples/hello_world.cpp`.
- Link against the static library.
- Include public headers from the library.
- Call functionality exposed by the example module.
- Print a simple message to the terminal.

The example should demonstrate the intended usage of the public API.

## 6. Testing

Include a minimal automated test executable integrated with CTest.

Requirements:

- Located in `tests/test_main.cpp`.
- Avoid external testing frameworks.
- Test functionality exposed through public interfaces.
- Return a non-zero exit code when a test fails.
- Integrate tests using `enable_testing()` and `add_test()`.

## 7. Build System

Use CMake to configure and build the project.

Requirements:

- Require CMake 3.20 or newer.
- Require C++20.
- Support GCC and Clang where possible.
- Build a static library.
- Build the example application.
- Build the test executable.
- Integrate CTest.
- Support Debug and Release configurations.
- Support incremental compilation.

Keep the CMake configuration straightforward and maintainable.

## 8. Dependencies

Avoid unnecessary third-party dependencies.

The project should compile using standard C++ development tools available on Ubuntu.

Required tools:

- GCC or Clang.
- CMake.
- GNU Make or Ninja.
- Git.

## 9. Documentation

Provide a `README.md` containing:

- Project overview.
- Project structure.
- Technology stack.
- Prerequisites.
- Build instructions.
- Debug configuration instructions.
- Release configuration instructions.
- Example execution instructions.
- Testing instructions.

Documentation should explain how to copy, rename, and adapt the template for new projects.

## 10. Version Control

Include a `.gitignore` excluding:

- Build directories.
- Compiled binaries.
- Object files.
- Static and shared libraries.
- Temporary files.
- IDE-specific temporary files.

The project should be ready for an initial Git commit.

## 11. Build Instructions

The project should support straightforward CMake commands.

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

### Run Example

```bash
./build/examples/hello_world
```

### Run Tests

```bash
ctest --test-dir build --output-on-failure
```

## 12. Acceptance Criteria

The implementation is considered complete when:

- CMake successfully configures the project.
- The static library compiles successfully.
- The library exposes a clearly separated public API.
- The initial example module demonstrates the modular architecture.
- The Hello World application links against the library.
- The application executes successfully.
- Automated tests pass.
- Debug and Release configurations work.
- Incremental compilation works.
- GCC compilation succeeds.
- Clang compatibility is maintained where possible.
- The project can be copied, renamed, and reused independently.
- New modules can be added without restructuring the project.

## 13. Implementation Guidelines

- Modify only necessary files.
- Follow established C++ conventions.
- Use strict types.
- Prefer procedural programming based on structs and functions.
- Avoid unnecessary abstractions.
- Avoid unnecessary dependencies.
- Do not introduce comments into the source code.
- Keep the implementation minimal.
- Preserve a clear separation between public interfaces and implementation details.

The resulting project should serve as a reusable foundation for developing modular C++ libraries of arbitrary complexity.