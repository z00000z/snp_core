# snp_core

C++ DLL 库项目，支持 CMake + vcpkg 和 CMake + Conan 两种构建方式。

## 项目结构

```
snp_core/
├── include/snp_core/          # 公共头文件（DLL 接口）
│   ├── Export.h               # DLL 导出宏
│   └── SnpCore.h              # 主接口
├── src/                       # 私有实现
│   └── SnpCore.cpp
├── tests/                     # Google Test 测试
│   ├── test_main.cpp
│   └── test_snp_core.cpp
├── thirdparty/                # 第三方源码库
│   ├── logger/
│   └── thread-pool/
├── CMakeLists.txt             # 主 CMake 配置
├── vcpkg.json                 # vcpkg 依赖配置
├── conanfile.py               # Conan 依赖配置
├── build.bat                  # vcpkg 编译脚本
├── run.bat                    # vcpkg 编译并运行测试脚本
├── build_conan.bat            # Conan 编译脚本
└── run_conan.bat              # Conan 编译并运行测试脚本
```

## 快速开始

### 方式一：使用 vcpkg（默认）

```bash
# 编译 Release 版本（默认）
.\build.bat

# 编译 Debug 版本
.\build.bat Debug

# 编译并运行测试
.\run.bat
```

### 方式二：使用 Conan

```bash
# 编译 Release 版本（默认）
.\build_conan.bat

# 编译 Debug 版本
.\build_conan.bat Debug

# 编译并运行测试
.\run_conan.bat
```

### 输出文件

**vcpkg 构建：**
```
build\x64-Release\
├── bin\
│   ├── snp_core.dll          # DLL 文件
│   └── snp_core_test.exe     # 测试程序
└── lib64\
    └── snp_core.lib          # 导入库（链接用）
```

**Conan 构建：**
```
build_conan\x64-Release\
├── bin\
│   ├── snp_core.dll          # DLL 文件
│   └── snp_core_test.exe     # 测试程序
└── lib\
    └── snp_core.lib          # 导入库（链接用）
```

---

## 操作指南

### 一、使用 vcpkg 增加依赖库

#### 1. 查找库名称

```bash
vcpkg search <库名>
# 例如：vcpkg search fmt
```

#### 2. 修改 vcpkg.json

```json
{
  "dependencies": [
    "eigen3",
    "spdlog",
    "cli11",
    "nlohmann-json",
    "gtest",
    "fmt"           // 新增依赖
  ]
}
```

#### 3. 安装依赖

```bash
vcpkg install
```

#### 4. 在 CMakeLists.txt 中使用

```cmake
find_package(fmt CONFIG REQUIRED)

target_link_libraries(${PROJECT_NAME}
    PRIVATE
    fmt::fmt
)
```

---

### 二、在 thirdparty 下增加源码库

#### 1. 创建目录结构

```
thirdparty/
└── mylibrary/
    ├── CMakeLists.txt
    ├── include/
    │   └── mylibrary/
    │       └── MyHeader.h
    └── src/
        └── MySource.cpp
```

#### 2. 编写 thirdparty/mylibrary/CMakeLists.txt

```cmake
cmake_minimum_required(VERSION 3.10)

add_library(mylibrary STATIC
    src/MySource.cpp
)

target_include_directories(mylibrary
    PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)
```

#### 3. 在 thirdparty/CMakeLists.txt 中添加

```cmake
add_subdirectory(mylibrary)
```

#### 4. 在主 CMakeLists.txt 中链接

```cmake
target_link_libraries(${PROJECT_NAME}
    PRIVATE
    mylibrary
)
```

---

### 三、使用 Google Test 增加单元测试

#### 1. 确保 vcpkg.json 包含 gtest

```json
{
  "dependencies": [
    "gtest"
  ]
}
```

#### 2. 创建测试文件 tests/test_xxx.cpp

```cpp
#include <gtest/gtest.h>
#include "snp_core/SnpCore.h"

using namespace snp_core;

// 测试夹具（可选）
class SnpCoreTest : public ::testing::Test {
protected:
    void SetUp() override {
        // 每个测试前的初始化
    }
    
    void TearDown() override {
        // 每个测试后的清理
    }
    
    SnpCore core;
};

// 简单测试
TEST(SnpCoreTest, AddOperation) {
    SnpCore core;
    core.initialize();
    EXPECT_EQ(core.add(2, 3), 5);
}

// 使用夹具的测试
TEST_F(SnpCoreTest, MultiplyOperation) {
    EXPECT_EQ(core.multiply(2, 3), 6);
}
```

#### 3. 常用断言

| 断言 | 说明 |
|------|------|
| `EXPECT_EQ(a, b)` | 等于 |
| `EXPECT_NE(a, b)` | 不等于 |
| `EXPECT_TRUE(cond)` | 为真 |
| `EXPECT_FALSE(cond)` | 为假 |
| `EXPECT_THROW(stmt, exc)` | 抛出异常 |
| `ASSERT_EQ(a, b)` | 等于（失败则终止） |

---

### 四、编译脚本使用

#### vcpkg 方式

**build.bat**
```bash
# 编译 Release（默认）
.\build.bat
.\build.bat Release

# 编译 Debug
.\build.bat Debug

# 编译并安装
.\build.bat Release -install
```

**run.bat**
```bash
# 编译并运行 Release 测试（默认）
.\run.bat
.\run.bat r

# 编译并运行 Debug 测试
.\run.bat d
.\run.bat Debug
```

#### Conan 方式

**build_conan.bat**
```bash
# 编译 Release（默认）
.\build_conan.bat
.\build_conan.bat Release

# 编译 Debug
.\build_conan.bat Debug

# 编译并运行测试
.\build_conan.bat Release -run
```

**run_conan.bat**
```bash
# 编译并运行 Release 测试（默认）
.\run_conan.bat
.\run_conan.bat r

# 编译并运行 Debug 测试
.\run_conan.bat d
.\run_conan.bat Debug
```

#### Conan 配置说明

**1. 安装 Conan**
```bash
pip install conan
```

**2. 配置 Conan 代理（国内用户）**
```bash
# 配置清华镜像
conan remote add tsinghua https://conan.tuna.tsinghua.edu.cn
conan remote update conancenter --url=https://conan.tuna.tsinghua.edu.cn
```

**3. 创建默认 profile（首次使用）**
```bash
conan profile detect --force
```

**4. 修改 conanfile.py 添加依赖**
```python
def requirements(self):
    self.requires("spdlog/1.12.0")
    self.requires("cli11/2.3.2")
    # 添加更多依赖...
```

---

### 五、打包输出 API 和 DLL

#### 1. 安装到指定目录

```bash
.\build.bat Release -install
```

输出到 `build\install\x64-Release\`：

```
build\install\x64-Release\
├── bin\
│   └── snp_core.dll          # DLL 文件
├── lib\
│   └── snp_core.lib          # 导入库
└── include\
    └── snp_core\             # 头文件
        ├── Export.h
        └── SnpCore.h
```

#### 2. 手动打包

创建发布包：

```bash
# 创建发布目录
mkdir snp_core_package
mkdir snp_core_package\bin
mkdir snp_core_package\lib
mkdir snp_core_package\include

# 复制文件
copy build\x64-Release\bin\snp_core.dll snp_core_package\bin\
copy build\x64-Release\lib64\snp_core.lib snp_core_package\lib\
xcopy /E include\snp_core snp_core_package\include\snp_core\
```

#### 3. 使用 DLL 的项目配置

**其他项目使用此 DLL 时需要：**

1. **头文件**：`include/snp_core/*.h`
2. **导入库**：`lib/snp_core.lib`（链接时使用）
3. **DLL 文件**：`bin/snp_core.dll`（运行时放在 EXE 同目录）

**CMake 示例：**

```cmake
# 设置 snp_core 路径
set(SNP_CORE_ROOT "C:/path/to/snp_core_package")

# 添加头文件
include_directories(${SNP_CORE_ROOT}/include)

# 链接导入库
link_directories(${SNP_CORE_ROOT}/lib)

add_executable(myapp main.cpp)
target_link_libraries(myapp snp_core.lib)
```

**Visual Studio 项目设置：**

1. **C/C++ → 附加包含目录**：`C:\path\to\snp_core_package\include`
2. **链接器 → 附加库目录**：`C:\path\to\snp_core_package\lib`
3. **链接器 → 输入 → 附加依赖项**：`snp_core.lib`
4. **运行时**：将 `snp_core.dll` 复制到 EXE 所在目录

---

## 开发规范

### 添加新功能流程

1. **定义接口**：在 `include/snp_core/SnpCore.h` 中添加方法声明
2. **实现功能**：在 `src/SnpCore.cpp` 中实现
3. **编写测试**：在 `tests/test_snp_core.cpp` 中添加测试用例
4. **运行测试**：`.\run.bat d` 确保所有测试通过

### DLL 导出规范

```cpp
// 公共 API 使用 SNP_CORE_API 宏
class SNP_CORE_API SnpCore {
public:
    void publicMethod();  // 自动导出
};

// C 接口也使用 SNP_CORE_API
extern "C" {
    SNP_CORE_API void* snp_core_create();
}
```

---

## 常见问题

### Q: vcpkg 安装失败怎么办？

```bash
# 更新 vcpkg
vcpkg update

# 重新安装
vcpkg install --recurse
```

### Q: 找不到 DLL？

确保 `snp_core.dll` 在以下位置之一：
- 可执行文件同目录
- 系统 PATH 环境变量中的目录
- 当前工作目录

### Q: 如何调试 DLL？

1. 编译 Debug 版本：`.\build.bat Debug`
2. 在 Visual Studio 中打开项目
3. 设置启动项目为 `snp_core_test`
4. F5 调试运行

---

## 依赖项

- CMake 3.10+
- Visual Studio 2022 (C++20)
- vcpkg
- Google Test
