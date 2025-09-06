# 使用 vcpkg 进行团队项目依赖项管理

本指南将介绍如何使用 vcpkg 管理项目依赖项，并确保团队中所有成员构建环境的一致性。

## 1. vcpkg 安装与集成

首先，每个团队成员都需要安装 vcpkg。

### 安装

1.  **克隆 vcpkg 仓库：**
    ```bash
    git clone https://github.com/microsoft/vcpkg.git
    ```
2.  **进入 vcpkg 目录：**
    ```bash
    cd vcpkg
    ```
3.  **启动 vcpkg：**
    ```bash
    ./bootstrap-vcpkg.sh # 在 Windows 上，使用 .\\bootstrap-vcpkg.bat
    ```

### 项目集成

为了实现无缝集成，请将 `VCPKG_ROOT` 环境变量设置为 vcpkg 的安装目录。这对于 CMake 找到 vcpkg 工具链文件至关重要。

```bash
export VCPKG_ROOT=/path/to/your/vcpkg
```

**注意：** 建议将其添加到您的 shell 配置文件（例如 `~/.bashrc`、`~/.zshrc`）中，或通过 IDE 的环境设置进行管理，以确保持久性。

## 2. 使用 `vcpkg.json` 声明依赖项

vcpkg 使用 `vcpkg.json` 文件来管理项目特定的依赖项。此文件应放置在项目的根目录中。

### `vcpkg.json` 示例

```json
{
  "dependencies": [
    "ryml",
    "fmt"
  ]
}
```

-   **`dependencies`**：一个字符串数组，其中每个字符串都是您的项目所需的 vcpkg 包的名称。

要安装这些依赖项，请导航到您的项目根目录（`vcpkg.json` 所在的目录）并运行：

```bash
/path/to/your/vcpkg/vcpkg install
```

此命令将读取您的 `vcpkg.json` 并安装所有列出的依赖项。这确保了团队中的每个人都使用与 vcpkg 基线定义的完全相同的库版本。

## 3. 将 vcpkg 与 CMake 结合使用

将 vcpkg 与 CMake 集成非常简单，这得益于 vcpkg 工具链文件。您的 `CMakeLists.txt` 需要配置为使用此工具链。

### `CMakeLists.txt` 配置

以下是如何设置 `CMakeLists.txt` 以与 vcpkg 协同工作的示例：

```cmake
cmake_minimum_required(VERSION 3.15)

# vcpkg 集成 - 必须在 project() 之前设置
if(DEFINED ENV{VCPKG_ROOT})
    set(VCPKG_TOOLCHAIN_FILE "$ENV{VCPKG_ROOT}/scripts/buildsystems/vcpkg.cmake")
    if(EXISTS "${VCPKG_TOOLCHAIN_FILE}")
        set(CMAKE_TOOLCHAIN_FILE "${VCPKG_TOOLCHAIN_FILE}" CACHE STRING "Vcpkg toolchain file")
    else()
        message(FATAL_ERROR "VCPKG_ROOT 已定义，但未找到 vcpkg 工具链文件：${VCPKG_TOOLCHAIN_FILE}")
    endif()
else()
    message(FATAL_ERROR "VCPKG_ROOT 环境变量未定义。请将其设置为您的 vcpkg 安装目录。")
endif()

project(YourProjectName CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 查找并链接您的依赖项
find_package(ryml CONFIG REQUIRED)

add_executable(YourExecutableName main.cpp)

target_link_libraries(YourExecutableName PRIVATE ryml::ryml)
```

### 说明

1.  **`VCPKG_ROOT` 检查**：`CMakeLists.txt` 首先检查 `VCPKG_ROOT` 环境变量是否已设置。如果未设置，它将发出致命错误，提醒用户进行设置。
2.  **工具链文件**：如果 `VCPKG_ROOT` 已设置，它将构建 `vcpkg.cmake` 工具链文件的路径并设置 `CMAKE_TOOLCHAIN_FILE`。这会告诉 CMake 使用 vcpkg 进行依赖项解析。
3.  **`find_package`**：设置工具链后，您可以对依赖项（例如 `ryml`）使用 `find_package`。vcpkg 将为这些包提供必要的 CMake 配置。
4.  **`target_link_libraries`**：将您的可执行文件或库与 vcpkg 提供的目标（例如 `ryml::ryml`）链接。

构建项目时，CMake 将自动使用 vcpkg 查找并链接声明的依赖项，确保与您的 `vcpkg.json` 保持一致。

## 4. 示例和最佳实践

### 版本控制

-   **提交 `vcpkg.json`**：始终将 `vcpkg.json` 文件提交到您的版本控制系统（例如 Git）。这确保了所有团队成员都具有相同的依赖项定义。
-   **不要提交 `vcpkg_installed`**：`vcpkg_installed` 目录（或 vcpkg 创建的类似目录）通常不应提交到版本控制。这些是特定于每台机器和配置的构建工件。将 `vcpkg_installed/` 添加到您的 `.gitignore` 中。

### 持续集成/持续部署 (CI/CD)

将 vcpkg 集成到您的 CI/CD 管道中，以自动化依赖项安装并确保一致的构建。在您的 CI 脚本中，在构建之前，请确保设置了 `VCPKG_ROOT` 并在项目根目录中运行 `vcpkg install`。

### 常见问题和故障排除

-   **`VCPKG_ROOT` 未定义**：如果您遇到 `VCPKG_ROOT` 未定义的错误，请确保在您的 shell 或 IDE 中正确设置了环境变量。
-   **缺少依赖项**：如果 CMake `find_package` 失败，请仔细检查依赖项是否列在您的 `vcpkg.json` 中，并且您已运行 `vcpkg install`。
-   **版本冲突**：vcpkg 通过提供一致的基线来帮助缓解此问题。如果出现冲突，请验证您的 `vcpkg.json` 并考虑使用 vcpkg 的[版本控制功能](https://vcpkg.io/en/docs/users/versioning.html)以进行更精细的控制。

通过遵循这些准则，您的团队可以利用 vcpkg 维护一个健壮且一致的依赖项管理工作流程。
