# Feature Architecture: Reusing the Project as a Library Template

## 1. Feature Specification

### Objective

Provide a repeatable procedure for creating a new, independent C++ library from the existing project template.

The process should allow a developer to copy the existing project, customize its identity, replace the example implementation, and produce a working library without changing the fundamental architecture.

The resulting project must have its own:

- Project directory.
- CMake project name.
- Library target.
- CMake alias.
- C++ namespace.
- Public include directory.
- Source files.
- Example application.
- Tests.
- README documentation.

### Step-by-step specification

#### Step 1. Copy the project directory

Create a complete copy of the existing project directory.

The copy must preserve the existing architecture:

- `include/`
- `src/`
- `examples/`
- `tests/`
- `CMakeLists.txt`
- `README.md`

Do not copy generated build directories or other temporary build artifacts.

The original project must remain unchanged.

**Expected result:** A new directory containing an independent copy of the template.

#### Step 2. Rename the project directory

Rename the copied directory to the new library's name.

For example:

`my_library` → `math_library`

The directory name should represent the new library.

This name will also serve as the default naming reference for subsequent configuration changes.

**Expected result:** The new project has its own directory.

#### Step 3. Rename the namespace and include directory

Rename the public include directory:

`include/my_library/` → `include/math_library/`

Update the C++ namespaces accordingly.

For example:

`my_library::example` → `math_library::example`

Update all corresponding header references in:

- Public headers.
- Source files.
- Examples.
- Tests.

The directory structure inside `include/` should continue reflecting the public namespace and module organization.

**Expected result:** The library exposes its public API through the new namespace and include path.

#### Step 4. Update the CMake project declaration

Modify the `project()` declaration in `CMakeLists.txt`.

Update:

- Project name.
- Project version, if necessary.

For example:

`my_library` → `math_library`

The project declaration identifies the CMake project, not necessarily every target within it.

**Expected result:** CMake recognizes the copied project under its new identity.

#### Step 5. Update the library target and alias

Rename the library target:

`my_library` → `math_library`

Rename its alias:

`my_library::my_library` → `math_library::math_library`

Update all references to the previous target name in:

- `target_include_directories()`
- `target_link_libraries()`
- Other relevant CMake commands.

The library must remain a static library unless the developer explicitly chooses another library type.

The alias should follow the existing `namespace::target` convention.

**Expected result:** The new library can be linked using its own target name.

#### Step 6. Replace or extend the example module

The existing example module provides a reference implementation.

Current structure:

- `include/my_library/example/example.hpp`
- `src/example/example.cpp`
- `examples/hello_world.cpp`

The developer should decide whether to:

1. Replace the example module with the actual library functionality.
2. Extend the example module with additional functionality.
3. Keep the example module as a demonstration of the library API.

The example application should demonstrate how an external consumer uses the public interface.

Update its include paths, namespace references, and output messages.

The example executable can retain its existing target name unless there is a specific reason to rename it.

**Expected result:** The example application demonstrates the new library rather than the original template functionality.

#### Step 7. Update the tests

Update `tests/test_main.cpp` to reference the new public headers and namespace.

Replace the original example assertion with tests relevant to the new library functionality.

Keep the existing testing architecture:

- A separate test executable.
- Linking against the library target.
- Registration through `enable_testing()` and `add_test()`.

Update the CTest test name if appropriate.

**Expected result:** The copied project has tests that validate its own functionality.

#### Step 8. Update the README

Replace the template documentation with information about the new library.

The README should describe:

1. Library name and purpose.
2. Project structure.
3. Requirements.
4. How to configure the project.
5. How to build the library.
6. How to build and run the example.
7. How to execute tests.
8. How to include and link the library.
9. Public API overview.

Remove references to the original template where they are no longer relevant.

**Expected result:** The README accurately describes the new project.

---

## 2. Implementation Plan

The implementation should follow the same order as the feature specification.

| Phase | Task                  | Description                                |
| ----- | --------------------- | ------------------------------------------ |
| 1     | Copy project          | Create an independent project directory.   |
| 2     | Rename directory      | Assign the new library name.               |
| 3     | Rename namespace      | Update public namespace and include paths. |
| 4     | Update CMake project  | Change the `project()` declaration.        |
| 5     | Update library target | Rename target and alias.                   |
| 6     | Update example        | Replace or extend the example module.      |
| 7     | Update tests          | Adapt tests to the new library.            |
| 8     | Update README         | Document the new project.                  |
| 9     | Validate              | Configure, build, and run tests.           |

### Recommended implementation order

I recommend implementing the feature in three logical stages.

**Stage A — Project identity**

- Copy directory.
- Rename directory.
- Rename include directory.
- Rename namespace.
- Update CMake project declaration.

**Stage B — Library functionality**

- Rename library target and alias.
- Update target references.
- Replace or extend the example.
- Update tests.

**Stage C — Documentation and validation**

- Update README.
- Configure CMake.
- Build the project.
- Run CTest.
- Verify that the original project remains unaffected.

This keeps the implementation straightforward and avoids introducing unnecessary automation.

---

## 3. Files That Need Modification

Based on the supplied project structure:

| File / Directory                         | Required changes                                               |
| ---------------------------------------- | -------------------------------------------------------------- |
| `CMakeLists.txt`                         | Project name, library target, alias, and references.           |
| `include/my_library/`                    | Rename directory to the new namespace.                         |
| `include/my_library/example/example.hpp` | Update namespace and potentially module API.                   |
| `src/example/example.cpp`                | Update header reference and namespace.                         |
| `examples/hello_world.cpp`               | Update header reference, namespace, and example functionality. |
| `tests/test_main.cpp`                    | Update header reference, namespace, and assertions.            |
| `README.md`                              | Replace template documentation with new library documentation. |

### Files that should retain their architecture

The following should generally remain structurally unchanged:

- `src/`
- `examples/`
- `tests/`
- CMake build configuration structure.
- Public/private separation.
- Static library architecture.

The objective is to customize the project, not redesign it.

---

## 4. Potential Risks

| Risk                                   | Impact                                    | Prevention                                            |
| -------------------------------------- | ----------------------------------------- | ----------------------------------------------------- |
| Incomplete namespace renaming          | Compilation failures                      | Search for remaining references to the old namespace. |
| Incorrect include paths                | Header resolution failures                | Keep public include paths consistent with namespaces. |
| Incorrect CMake target references      | CMake configuration failures              | Update every reference to the old target.             |
| Original project accidentally modified | Loss of template integrity                | Perform all operations on the copied directory.       |
| Old tests retained                     | Incorrect test coverage                   | Replace template-specific assertions.                 |
| Outdated README                        | Confusing project documentation           | Review all references to the original library.        |
| Copying build artifacts                | Unnecessary files and stale configuration | Exclude generated build directories.                  |
| Inconsistent project naming            | Confusing project identity                | Use a consistent naming convention.                   |

### One architectural consideration

The existing CMake configuration exposes headers through:

`$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>`

This is sufficient for the current build-tree usage.

It does not, by itself, provide an installation interface for consuming the library after installation.

**Recommendation:** Do not introduce installation support as part of this feature. Keep the existing architecture and treat installation as a separate feature.

---

## 5. Acceptance Criteria

The feature is complete when all the following conditions are satisfied.

### Project creation

- [ ] The original project can be copied into a new directory.
- [ ] The new directory can be renamed independently.
- [ ] The original project remains unchanged.
- [ ] Generated build artifacts are not copied.

### Project identity

- [ ] The public include directory uses the new library name.
- [ ] The C++ namespace uses the new library name.
- [ ] Public headers use the correct namespace.
- [ ] Source files reference the correct headers.
- [ ] The CMake `project()` declaration uses the new name.
- [ ] The library target uses the new name.
- [ ] The CMake alias uses the new name.

### Functionality

- [ ] The example application uses the new library.
- [ ] The example links against the new library target.
- [ ] Tests reference the new public API.
- [ ] Tests pass successfully.
- [ ] The library builds independently.

### Documentation

- [ ] README describes the new library.
- [ ] README contains correct build instructions.
- [ ] README documents the example.
- [ ] README documents how to run tests.
- [ ] No obsolete references to the original project remain.

### Final validation

- [ ] CMake configuration succeeds.
- [ ] Compilation succeeds.
- [ ] The example executable runs.
- [ ] CTest reports successful tests.
- [ ] The original template still builds successfully.

---

## 6. Scope Boundaries

To keep this feature minimal, the following are explicitly outside its scope:

- Automatic project generation.
- A project-renaming script.
- CMake installation support.
- Package managers.
- Dependency management.
- CI/CD configuration.
- Shared library support.
- Changes to the existing directory architecture.

These can be introduced independently later.

## 7. Final Architectural Decision

**This should be a documentation-focused feature, not a code feature.**

The existing CMake architecture already supports creating independent libraries from the template.

No new C++ functionality or build-system abstractions are necessary.

The main deliverable is an improved README section that explains the complete reuse procedure, including the relationship between:

- Project directory name.
- CMake project name.
- Library target.
- CMake alias.
- C++ namespace.
- Public include directory.

The most important principle is:

**A copied project should become an independent library through consistent renaming and customization, without requiring architectural changes.**
