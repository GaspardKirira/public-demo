# public-demo

Header-only C++ library scaffold.

## Principles

This scaffold is generated to stay deterministic, composable, and registry-safe.

Key rules:

- tests are OFF by default
- examples are OFF by default
- the library exposes a stable alias target
- example targets are prefixed to avoid collisions
- the package is safe for add_subdirectory(...) and Vix registry integration

## Targets

Canonical target:

```cmake
public-demo::public-demo
```

## Manifest

This project includes a `vix.json` manifest.

For libraries, `vix.json` is used to describe package metadata and declared dependencies.

Important:

- `vix.json` stores declared dependency requirements
- `vix.lock` stores exact resolved versions for reproducible installs
- `vix add` updates both `vix.json` and `vix.lock`
- `vix install` installs dependencies from `vix.lock`

Example:

```bash
vix add gk/json@^1.0.0
vix install
```

## Build

Build project:

```bash
vix build
```

Build with tests enabled:

```bash
vix build -- -Dpublic-demo_BUILD_TESTS=ON
```

Build with examples enabled:

```bash
vix build -- -Dpublic-demo_BUILD_EXAMPLES=ON
```

Build tests and examples:

```bash
vix build -- -Dpublic-demo_BUILD_TESTS=ON -Dpublic-demo_BUILD_EXAMPLES=ON
```

## Tests

Tests are disabled by default for header-only libraries.

Enable them first:

```bash
vix build --build-target all -- -Dpublic-demo_BUILD_TESTS=ON
```

Then run:

```bash
vix tests
```

## Notes

- Uses embedded Vix CMake presets for library builds
- Automatically configures and builds with Vix
- Pass extra CMake flags after `--`
- Edit `vix.json` metadata before publishing the package
