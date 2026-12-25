# cpp-playground — a C++23 cargo-generate template

This repository is a [cargo-generate](https://cargo-generate.github.io/cargo-generate/)
template (**no Rust required**). It scaffolds a **C++23 + CMake + Ninja + Clang**
project whose `src/main.cpp` contains nothing but
`std::println("Hello, {{ project-name }}!")` (from `<print>`) — clean enough to start
coding right away.

## Usage

```bash
# Generate from git (recommended; tags/branches allowed)
cargo generate --git https://github.com/jason-darcy/CPP23-Template --name my-project

# Generate from a local directory
cargo generate --path . --name my-project

# Generate into the current directory (no subfolder)
cargo generate --path . --init
```

You will be prompted for:

| Placeholder | Description | Default |
| --- | --- | --- |
| `project-name` | Built-in; converted to kebab-case when needed | prompted |
| `crate_name` | Built-in snake_case form of `project-name`, used as CMake target / binary name | automatic |
| `authors` | Built-in, from `git config user.name <email>`; used in LICENSE and README | automatic |
| `description` | Project description, written into `CMakeLists.txt` (`DESCRIPTION`) and README | `A modern C++23 project skeleton` |
| `year` | Copyright year, written into LICENSE | `2026` |

Non-interactive (CI / scripts):

```bash
cargo generate --path . --name my-project --silent \
  --define description="My C++ project" \
  --define year=2026
```

After generating:

```bash
cd my-project
mise trust       # needed once for a new mise.toml
mise bootstrap   # optional: install cmake / ninja / llvm
mise run play    # configure + build + run
```

## Template layout

```text
.
├── cargo-generate.toml           # template config (placeholders / ignore); never copied
├── TEMPLATE.md                   # this file; never copied
├── README.md                     # README of the generated project (contains placeholders)
├── LICENSE                       # MIT, year and author from placeholders
├── CMakeLists.txt                # project({{ crate_name }}) + C++23
├── .clangd                       # clangd config
├── mise.toml                     # dependency bootstrap + play/clean tasks
└── src
    └── main.cpp                  # entry point: std::println("Hello, {{ project-name }}!")
```

## Generate this project

```bash
cargo generate --git https://github.com/jason-darcy/CPP23-Template --name my-project
```

## Maintenance notes

- **Every text file is rendered with Liquid**, file names included. To emit a literal
  `{{` / `{%`, wrap it in `{% raw %}...{% endraw %}`.
- `ignore`: paths are **not copied** into the generated project. Matching is by path
  prefix and **does not support globs** (`"src/domain"` drops the whole directory,
  `"sub/**"` has no effect).
- `exclude`: copied as-is, **not rendered**.
- `include`: allow-list mode, only the listed paths are copied.
- A file ending in `.liquid` is always rendered and loses that suffix.
- `cargo-generate.toml` and `.git` never end up in the generated project.

## Verifying the template locally

```bash
# Generate into a temp dir (--path includes uncommitted changes, handy while editing)
rm -rf /tmp/demo-out && cargo generate --path . --name demo --destination /tmp/demo-out -a -s \
  --define description=demo --define year=2026

cmake -B /tmp/demo-out/demo/build -S /tmp/demo-out/demo -G Ninja \
  -DCMAKE_CXX_COMPILER="$(brew --prefix llvm)/bin/clang++"
cmake --build /tmp/demo-out/demo/build
/tmp/demo-out/demo/build/demo   # => Hello, demo!
```
