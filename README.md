# cpp-playground

一个现代 **C++23** 项目模板：CMake 4.4+ + Ninja + Clang + C++20 Modules，开箱即用的工程骨架。

用来快速试验 C++23 新特性（`std::println`、显式对象参数、模块化……），也可以直接作为新项目的起点。

## 特性

- **C++23** — `CMAKE_CXX_STANDARD 23`，严格模式（`CXX_EXTENSIONS OFF`）
- **C++20 Modules** — 通过 CMake 的 `FILE_SET CXX_MODULES` 原生支持模块，无需手工处理 BMI
- **模块化目录结构** — 模块名与路径一一对应（`domain.user` → `src/domain/user/user.cppm`）
- **Ninja + compile_commands.json** — 增量构建快，编辑器可直接消费编译数据库
- **clangd 就绪** — 附带 `.clangd` 配置（`-std=c++23`、`-stdlib=libc++`），并启用模块支持
- **mise bootstrap** — 声明式安装 cmake / ninja / llvm，一条命令完成配置、构建、运行
- **MIT License**

## 环境要求

| 依赖 | 版本 | 说明 |
| --- | --- | --- |
| CMake | ≥ 4.4 | 需要 `FILE_SET CXX_MODULES` 与 C++23 标准支持 |
| Ninja | 任意较新版本 | 默认生成器 |
| Clang | 支持 C++23 与 modules | 模板默认使用 Homebrew LLVM |
| libc++ | 随 LLVM | 模块 + `std::println` 需要 |
| [mise](https://mise.jdx.dev/) | 可选 | 一键 bootstrap 依赖并运行任务 |

### 一键 bootstrap（推荐）

`mise.toml` 通过 `[bootstrap.packages]` 声明了系统依赖，执行：

```bash
mise bootstrap
```

会自动 `brew install cmake ninja llvm`（已安装则跳过），无需手动逐个安装。

### 手动安装

```bash
brew install cmake ninja llvm
```

> 编译器路径通过 `$(brew --prefix llvm)/bin/clang++` 解析，Intel / Apple Silicon 通用。
> 使用其他工具链时，修改 `mise.toml` 中的 `CMAKE_CXX_COMPILER`，或直接手动传参。

## 快速开始

### 使用 mise（推荐）

```bash
mise run play
```

该任务会依次执行：

1. `cmake -B build -S . -G Ninja -DCMAKE_CXX_COMPILER="$(brew --prefix llvm)/bin/clang++" -DCMAKE_EXPORT_COMPILE_COMMANDS=ON`
2. `cmake --build build`
3. `./build/cpp_playground`

### 手动构建

```bash
cmake -B build -S . -G Ninja \
  -DCMAKE_CXX_COMPILER="$(brew --prefix llvm)/bin/clang++" \
  -DCMAKE_EXPORT_COMPILE_COMMANDS=ON

cmake --build build
./build/cpp_playground
```

运行输出：

```text
User1 name is Jason, and he is 23 years old.
User2 name is Lauren, and she is 20 years old.
```

## 目录结构

```text
.
├── .clangd                       # clangd 配置（C++23 + libc++）
├── CMakeLists.txt                # 构建定义
├── mise.toml                     # mise bootstrap 依赖 + 构建运行任务
├── src
│   ├── main.cpp                  # 入口，import domain.user
│   └── domain
│       └── user
│           ├── user.cppm         # 模块接口单元：export module domain.user;
│           └── user.cpp          # 模块实现单元：module domain.user;
└── build/                        # 构建产物（已忽略）
```

## 模块约定

一个模块由 **接口单元**（`.cppm`）和可选的 **实现单元**（`.cpp`）组成，二者共享同一个模块名：

```cpp
// src/domain/user/user.cppm
module;                 // 全局模块片段：放 #include
#include <string>

export module domain.user;

export class User {
private:
    std::string display_name { "" };
    int age { 0 };
public:
    User() = default;
    User(std::string display_name, int age);
    void set_display_name(this User &self, std::string display_name);
    std::string get_display_name();
    void set_age(this User &self, int age);
    int get_age();
};
```

```cpp
// src/domain/user/user.cpp
module;
#include <string>

module domain.user;

User::User(std::string display_name, int age) : display_name { display_name }, age { age } {}
// ...
```

```cpp
// src/main.cpp
import domain.user;

#include <print>

auto main() -> int {
  User u1 { "Jason", 23 }, u2 { "Lauren", 20 };
  std::println("User1 name is {}, and he is {} years old.", u1.get_display_name(), u1.get_age());
  return 0;
}
```

### 新增一个模块

以 `domain.post` 为例：

1. 新建 `src/domain/post/post.cppm`，内容为 `export module domain.post;` + 声明
2. （可选）新建 `src/domain/post/post.cpp`，内容为 `module domain.post;` + 实现
3. 在 `CMakeLists.txt` 中登记：

```cmake
add_executable(cpp_playground
  src/main.cpp
  src/domain/user/user.cpp
  src/domain/post/post.cpp
)

target_sources(cpp_playground
  PRIVATE
    FILE_SET CXX_MODULES
  FILES
    src/domain/user/user.cppm
    src/domain/post/post.cppm
)
```

4. 在使用处 `import domain.post;`

> 模块名以点分层级，与 `src/` 下的目录层级保持一致，便于检索和扩展。

## 涉及的 C++23 特性

- **`std::println` / `std::print`**（`<print>`）— 类型安全的格式化输出，替代 `iostream`
- **显式对象参数（Deducing `this`）** — `void set_age(this User &self, int age);`，把对象作为显式参数传入
- **C++20 Modules** — `import` / `export module`，编译更快、无头文件宏污染

## 编辑器支持

仓库包含 `.clangd`：

```yaml
CompileFlags:
  Add:
    - -std=c++23
    - -stdlib=libc++
```

配合 `build/compile_commands.json`（由 `-DCMAKE_EXPORT_COMPILE_COMMANDS=ON` 生成），clangd 可获得准确的补全、跳转与诊断，包括模块解析。

## 清理

```bash
rm -rf build .cache
```

## License

[MIT](./LICENSE) © 2026 Jason Darcy
