# {{ project-name }}

{{ description }}

A modern **C++23** project scaffold: CMake 4.4+ + Ninja + Clang, ready to build.

> Generated from the [CPP23-Template](https://github.com/jason-darcy/CPP23-Template)
> cargo-generate template:
>
> ```bash
> cargo generate --git https://github.com/jason-darcy/CPP23-Template --name my-project
> ```

## Features

- **C++23** — `CMAKE_CXX_STANDARD 23`, strict mode (`CXX_EXTENSIONS OFF`)
- **`std::println`** — type-safe formatted output via `<print>`, no `iostream` needed
- **Ninja + compile_commands.json** — fast incremental builds, editor-friendly
- **clangd ready** — ships a `.clangd` config (`-std=c++23`, `-stdlib=libc++`)
- **mise bootstrap** — declarative cmake / ninja / llvm install, one command to configure, build and run
- **MIT License**

## Requirements

| Dependency | Version | Notes |
| --- | --- | --- |
| CMake | ≥ 4.4 | C++23 standard support |
| Ninja | any recent version | Default generator |
| Clang | C++23 capable | Homebrew LLVM is the default |
| libc++ | bundled with LLVM | `<print>` requires libc++ / libstdc++ 13+ |
| [mise](https://mise.jdx.dev/) | optional | Bootstrap dependencies and run tasks |

### One-command bootstrap (recommended)

`mise.toml` declares system dependencies through `[bootstrap.packages]`:

```bash
mise bootstrap
```

This runs `brew install cmake ninja llvm` (skipped when already installed), so you
don't have to install each one by hand.

### Manual install

```bash
brew install cmake ninja llvm
```

> The compiler path is resolved via `$(brew --prefix llvm)/bin/clang++`, which works
> on both Intel and Apple Silicon. With a different toolchain, change
> `CMAKE_CXX_COMPILER` in `mise.toml` or pass it on the command line.

## Quick start

### With mise (recommended)

```bash
mise trust        # first run: trust this repo's mise.toml
mise bootstrap    # optional: install cmake / ninja / llvm
mise run play     # configure + build + run
mise run clean    # remove build/ and .cache/
```

### Manual build

```bash
cmake -B build -S . -G Ninja \
  -DCMAKE_CXX_COMPILER="$(brew --prefix llvm)/bin/clang++"

cmake --build build
./build/{{ crate_name }}
```

Output:

```text
Hello, {{ project-name }}!
```

## Layout

```text
.
├── .clangd                       # clangd config (C++23 + libc++)
├── CMakeLists.txt                # build definition
├── mise.toml                     # mise bootstrap deps + build/run tasks
├── src
│   └── main.cpp                  # entry point
└── build/                        # build output (git-ignored)
```

## Entry point

```cpp
// src/main.cpp
#include <print>

auto main() -> int {
  std::println("Hello, {{ project-name }}!");
  return 0;
}
```

`std::println` supports `{}` placeholders and format specs (e.g. `{:>8}`, `{:.2f}`).
It is safer and faster than `std::cout`, and requires no per-type `operator<<`
overloads.

## C++23 in use

- **`std::println` / `std::print`** (`<print>`) — type-safe formatted output instead of `iostream`

## Editor support

The repo ships a `.clangd` file:

```yaml
CompileFlags:
  Add:
    - -std=c++23
    - -stdlib=libc++
```

`CMakeLists.txt` enables `CMAKE_EXPORT_COMPILE_COMMANDS`, so
`build/compile_commands.json` is picked up by clangd automatically, giving accurate
completion, navigation and diagnostics.

## License

[MIT](./LICENSE) © {{ year }} {{ authors }}
