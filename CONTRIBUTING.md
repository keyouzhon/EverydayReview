# 贡献指南

感谢您对跨平台 Markdown 笔记复习系统的关注！

## 开发环境设置

### 1. 克隆仓库
```bash
git clone <repository-url>
cd note-review-system
```

### 2. 安装依赖

#### 使用 vcpkg（推荐）
```bash
vcpkg install nlohmann-json rapidcheck
```

#### 手动安装
参见 `third_party/README.md` 中的说明。

### 3. 构建项目
```bash
mkdir build && cd build
cmake ..
cmake --build .
```

## 代码规范

### C++ 风格
- 使用 C++20 标准特性
- 遵循现代 C++ 最佳实践
- 使用智能指针管理资源
- 优先使用 STL 容器和算法

### 命名约定
- 类名：PascalCase（如 `ReviewScheduler`）
- 函数名：PascalCase（如 `GetDueItems`）
- 变量名：snake_case（如 `review_plan`）
- 常量：UPPER_SNAKE_CASE（如 `MAX_RETRIES`）
- 接口：I 前缀（如 `IFileSystemAdapter`）

### 文件组织
- 头文件使用 `.h` 扩展名
- 实现文件使用 `.cpp` 扩展名
- 每个类一个文件
- 头文件包含保护使用 `#pragma once`

## 提交规范

### 提交消息格式
```
<type>(<scope>): <subject>

<body>

<footer>
```

类型（type）：
- `feat`: 新功能
- `fix`: 错误修复
- `docs`: 文档更新
- `style`: 代码格式（不影响功能）
- `refactor`: 重构
- `test`: 测试相关
- `chore`: 构建/工具相关

示例：
```
feat(business): implement FSRS algorithm core logic

- Add stability calculation
- Add difficulty adjustment
- Add next review date computation

Closes #123
```

## 测试要求

### 单元测试
- 为新功能编写单元测试
- 测试覆盖核心逻辑
- 使用描述性测试名称

### 属性测试
- 为通用属性编写属性测试
- 使用 RapidCheck 框架
- 至少运行 100 次迭代

### 集成测试
- 测试模块间交互
- 验证端到端流程

## Pull Request 流程

1. Fork 仓库
2. 创建功能分支（`git checkout -b feature/amazing-feature`）
3. 提交更改（`git commit -m 'feat: add amazing feature'`）
4. 推送到分支（`git push origin feature/amazing-feature`）
5. 创建 Pull Request

### PR 检查清单
- [ ] 代码遵循项目风格
- [ ] 添加了必要的测试
- [ ] 所有测试通过
- [ ] 更新了相关文档
- [ ] 提交消息清晰明确

## 架构指南

### 模块职责

详细的架构说明请参见 [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md)。

**Platform Layer**
- 封装平台特定 API
- 提供统一接口
- 处理跨平台差异
- 示例：`FileSystemAdapter`, `ConsoleAdapter`

**Data Layer**
- 数据持久化
- 文件 I/O
- 数据格式转换
- 示例：`ReviewPlanRepository`, `SessionStateRepository`

**Business Layer**
- 核心业务逻辑
- FSRS 算法
- 会话管理
- 内容哈希
- 示例：`ReviewScheduler`, `SessionManager`, `ContentHashManager`

**UI Layer**
- 用户交互
- 命令解析
- 输出格式化
- 示例：`InteractiveShell`, `TableRenderer`, `StatisticsDisplay`

### 添加新功能

1. **设计阶段**
   - 确定功能属于哪一层
   - 设计接口（继承自 `I*` 接口）
   - 考虑依赖关系

2. **实现阶段**
   - 在相应层创建接口
   - 实现具体类
   - 更新模块的 CMakeLists.txt
   - 添加必要的依赖

3. **测试阶段**
   - 编写单元测试
   - 编写属性测试（如适用）
   - 运行所有测试确保无回归

4. **文档阶段**
   - 更新相关文档
   - 添加代码注释
   - 更新 README 如有必要

### 添加新命令示例

```cpp
// 1. 在 InteractiveShell.h 中声明
void HandleNewCommand(const std::vector<std::string>& args);

// 2. 在 InteractiveShell.cpp 中实现
void InteractiveShell::HandleNewCommand(const std::vector<std::string>& args) {
    // 实现命令逻辑
    // 使用现有服务（scheduler, session_manager 等）
}

// 3. 在 ExecuteCommand 中注册
if (command == "newcmd") {
    HandleNewCommand(tokens);
}

// 4. 在 ShowHelp 中添加帮助文本
console_->Print("  newcmd <args>  - Description of new command\n");

// 5. 编写测试
TEST(InteractiveShellTest, NewCommandWorks) {
    // 测试新命令
}
```

## 调试技巧

### 使用调试器

**Visual Studio (Windows)**:
```
1. 在 CMake 配置中选择 Debug 配置
2. 设置断点
3. F5 启动调试
```

**GDB (Linux)**:
```bash
cmake .. -DCMAKE_BUILD_TYPE=Debug
cmake --build .
gdb ./review_system
(gdb) break main
(gdb) run
```

### 常见问题

**UTF-8 显示问题**:
- Windows: 确保控制台代码页设置为 65001
- Linux: 确保 LANG 环境变量设置正确

**文件时间问题**:
- 检查平台特定实现
- 验证时区设置

**测试失败**:
- 运行 `ctest --verbose` 查看详细输出
- 检查测试数据文件是否存在
- 验证临时目录权限

## 问题报告

报告问题时请包含：

**环境信息**:
- 操作系统和版本（如 Windows 11, Ubuntu 22.04）
- 编译器和版本（如 MSVC 19.44, GCC 11.3）
- CMake 版本
- 第三方库版本

**问题描述**:
- 重现步骤（详细的操作序列）
- 预期行为（应该发生什么）
- 实际行为（实际发生了什么）
- 错误消息/日志（完整的错误输出）
- 截图（如适用）

**额外信息**:
- 是否在多个平台上测试
- 是否是回归问题（之前工作过）
- 相关的配置文件内容

## 代码审查清单

提交 PR 前请检查：

- [ ] 代码遵循项目风格指南
- [ ] 所有新功能都有单元测试
- [ ] 所有测试通过（`ctest`）
- [ ] 没有编译警告
- [ ] 更新了相关文档
- [ ] 提交消息清晰明确
- [ ] 代码有适当的注释
- [ ] 没有调试代码（如 `cout`, `printf`）
- [ ] 资源正确释放（无内存泄漏）
- [ ] 错误处理适当

## 联系方式

[待添加]

## 许可证

通过贡献代码，您同意您的贡献将在与项目相同的许可证下发布。

## 致谢

感谢所有贡献者的付出！您的贡献使这个项目变得更好。
