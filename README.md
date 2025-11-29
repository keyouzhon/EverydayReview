# 跨平台 Markdown 笔记复习系统

一个基于 **FSRS（Free Spaced Repetition Scheduler）** 算法的跨平台笔记复习系统，支持 Windows 和 Linux，提供交互式命令行界面和会话状态管理。

## 功能特点

### 核心功能
- 🔄 **FSRS 算法**: 智能间隔重复学习算法，根据复习表现动态调整复习间隔
- 💻 **跨平台支持**: 原生支持 Windows 和 Linux，使用平台特定 API 优化性能
- 🎯 **交互式界面**: 类似 MySQL 客户端的交互式命令行界面，支持命令历史和自动补全
- 📊 **会话管理**: 支持分段复习，自动保存当天复习进度，跨天自动创建新会话
- 🔍 **内容检测**: 基于 SimHash 算法的内容变化检测，自动识别大幅修改的笔记
- 📈 **统计可视化**: 复习统计、连续天数追踪和未来 7 天复习压力预测
- 🌐 **UTF-8 支持**: 完整支持中文等宽字符，表格对齐正确
- 🎨 **彩色输出**: 使用颜色编码突出显示重要信息（难度、稳定度等）

### 技术特性
- **模块化架构**: 分层设计（Platform/Data/Business/UI），易于维护和扩展
- **C++20 标准**: 使用现代 C++ 特性，类型安全，性能优异
- **JSON 格式**: 会话状态和内容哈希映射使用 JSON 格式存储
- **TSV 格式**: 复习计划使用 TSV 格式，易于人工查看和编辑
- **属性测试**: 使用 RapidCheck 进行属性测试，确保代码正确性
- **单元测试**: 完整的单元测试覆盖，使用 Google Test 框架
- **依赖注入**: 使用接口和依赖注入，便于测试和模块替换

## 快速开始

### 前置要求
- **CMake** 3.16 或更高版本
- **C++20 编译器**:
  - Windows: MSVC 2019+ 或 MinGW-w64 (GCC 10+)
  - Linux: GCC 10+ 或 Clang 11+
- **nlohmann/json** (header-only，已包含在 third_party/)
- **RapidCheck** (可选，用于属性测试)

### 构建

**Windows (MSVC):**
```cmd
mkdir build
cd build
cmake .. -G "Visual Studio 16 2019" -A x64
cmake --build . --config Release
```

编译完成后，可执行文件位于 `build/Release/review_system.exe`

**Windows (MinGW):**
```cmd
mkdir build
cd build
cmake .. -G "MinGW Makefiles"
cmake --build .
```

**Linux:**
```bash
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build . -j$(nproc)
```

详细构建说明和故障排除请参见 [BUILD.md](BUILD.md)。

### 使用

#### 启动系统

**重要**: 将 `review_system.exe` 复制到你的笔记文件夹中，然后在该文件夹中运行。程序会自动扫描当前目录及所有子目录下的 `.md` 文件。

```bash
# Windows - 在笔记文件夹中运行
.\review_system.exe

# Linux - 在笔记文件夹中运行
./review_system

# 或者指定笔记目录
.\review_system.exe --notes "D:\MyNotes"
```

系统启动后会自动：
1. 扫描当前目录及所有子目录下的 `.md` 文件（跳过隐藏目录和 build 等系统目录）
2. 在当前目录创建 `.review_data` 文件夹存储复习数据
3. 加载或创建当天的会话状态
4. 进入交互式命令行界面

#### 交互式命令

```
review> list          # 或 ls, l
显示所有到期需要复习的笔记，包含文件路径、难度、稳定度等信息
表格会自动对齐，正确处理中文等宽字符

review> mark 1 good   # 或 m 1 good
标记第1个笔记为已复习，评分为 "good"
评分选项：again (1), hard (2), good (3), easy (4)

review> stats         # 或 s
显示复习统计信息：
- 📅 连续复习天数
- 📝 总复习次数
- 🧠 记忆保留率
- 📊 未来 7 天复习压力预测（ASCII 柱状图）

review> scan
手动扫描新文件，自动添加到复习计划

review> help          # 或 ?, h
显示所有可用命令

review> exit          # 或 quit, q
保存状态并退出

review> help
显示所有可用命令和使用说明

review> exit
保存当前状态并退出
```

#### 可用命令详解

| 命令 | 别名 | 参数 | 说明 |
|------|------|------|------|
| `list` | `ls` | 无 | 显示所有到期笔记的表格 |
| `mark` | 无 | `<file> <rating>` | 标记笔记为已复习，rating 为 again/hard/good/easy |
| `stats` | 无 | 无 | 显示复习统计和未来压力预测 |
| `scan` | 无 | 无 | 手动扫描目录，发现新的 Markdown 文件 |
| `help` | `?` | 无 | 显示帮助信息 |
| `exit` | `quit` | 无 | 保存状态并退出程序 |

#### 评分说明

- **again**: 完全忘记，需要重新学习（难度增加，间隔重置）
- **hard**: 勉强记得，需要更频繁复习（难度增加，间隔缩短）
- **good**: 正常记忆，按标准间隔复习（难度保持，间隔正常增长）
- **easy**: 轻松记得，可以延长复习间隔（难度降低，间隔大幅增长）

## 架构设计

系统采用分层模块化架构，遵循依赖倒置原则和单一职责原则：

```
┌─────────────────────────────────────┐
│     Presentation Layer (UI)         │
│  - InteractiveShell                 │  ← 用户交互、命令解析
│  - TableRenderer                    │  ← 表格格式化、宽字符处理
│  - StatisticsDisplay                │  ← 统计可视化、ASCII 图表
└─────────────────────────────────────┘
              ↓
┌─────────────────────────────────────┐
│     Business Logic Layer            │
│  - ReviewScheduler (FSRS)           │  ← FSRS 算法实现
│  - SessionManager                   │  ← 会话状态管理
│  - ContentHashManager               │  ← SimHash 内容检测
│  - StatisticsCalculator             │  ← 统计指标计算
└─────────────────────────────────────┘
              ↓
┌─────────────────────────────────────┐
│     Data Access Layer               │
│  - ReviewPlanRepository             │  ← TSV 格式读写
│  - SessionStateRepository           │  ← JSON 格式读写
│  - HashMapRepository                │  ← 哈希映射持久化
│  - FileDiscovery                    │  ← 文件扫描和发现
└─────────────────────────────────────┘
              ↓
┌─────────────────────────────────────┐
│     Platform Abstraction Layer      │
│  - FileSystemAdapter                │  ← 跨平台文件操作
│  - ConsoleAdapter                   │  ← 跨平台控制台操作
└─────────────────────────────────────┘
```

### 项目结构

```
note-review-system/
├── CMakeLists.txt              # 主构建配置
├── README.md                   # 本文档
├── BUILD.md                    # 详细构建说明
├── CONTRIBUTING.md             # 贡献指南
├── PROJECT_SETUP.md            # 项目设置总结
│
├── src/                        # 源代码
│   ├── main.cpp                # 程序入口
│   │
│   ├── platform/               # 平台抽象层
│   │   ├── CMakeLists.txt
│   │   ├── file_system_adapter.h/cpp    # 文件系统操作
│   │   └── console_adapter.h/cpp        # 控制台操作
│   │
│   ├── data/                   # 数据访问层
│   │   ├── CMakeLists.txt
│   │   ├── review_plan_repository.h/cpp      # 复习计划持久化
│   │   ├── session_state_repository.h/cpp    # 会话状态持久化
│   │   ├── hash_map_repository.h/cpp         # 哈希映射持久化
│   │   └── file_discovery.h/cpp              # 文件发现
│   │
│   ├── business/               # 业务逻辑层
│   │   ├── CMakeLists.txt
│   │   ├── review_scheduler.h/cpp            # FSRS 算法
│   │   ├── session_manager.h/cpp             # 会话管理
│   │   ├── content_hash_manager.h/cpp        # 内容哈希
│   │   └── statistics_calculator.h/cpp       # 统计计算
│   │
│   └── ui/                     # 表示层
│       ├── CMakeLists.txt
│       ├── interactive_shell.h/cpp           # 交互式 Shell
│       ├── table_renderer.h/cpp              # 表格渲染
│       └── statistics_display.h/cpp          # 统计显示
│
├── include/                    # 公共头文件
│   ├── models.h                # 数据模型定义
│   └── serialization.h         # 序列化工具
│
├── tests/                      # 测试套件
│   ├── CMakeLists.txt
│   ├── unit/                   # 单元测试
│   │   ├── test_platform.cpp
│   │   ├── test_data_access.cpp
│   │   ├── test_serialization.cpp
│   │   ├── test_review_scheduler.cpp
│   │   ├── test_session_manager.cpp
│   │   ├── test_content_hash.cpp
│   │   ├── test_statistics_calculator.cpp
│   │   ├── test_table_renderer.cpp
│   │   ├── test_statistics_display.cpp
│   │   └── test_interactive_shell.cpp
│   ├── property/               # 属性测试（RapidCheck）
│   └── integration/            # 集成测试
│       └── test_application.cpp
│
├── third_party/                # 第三方依赖
│   ├── README.md               # 依赖安装说明
│   ├── json/                   # nlohmann/json
│   │   └── include/nlohmann/json.hpp
│   └── rapidcheck/             # RapidCheck
│       └── include/
│
├── docs/                       # 文档
│   └── SERIALIZATION_IMPLEMENTATION.md
│
├── test_notes/                 # 测试用笔记
│   ├── sample1.md
│   └── sample2.md
│
└── .kiro/specs/                # 规格文档
    └── cross-platform-review-system/
        ├── requirements.md     # 需求文档
        ├── design.md           # 设计文档
        └── tasks.md            # 任务列表
```

详细的架构设计和模块职责请参见 [设计文档](.kiro/specs/cross-platform-review-system/design.md)。

## 数据格式

系统使用三种数据文件来管理复习状态：

### 1. 复习计划 (review_plan.tsv)

TSV（Tab-Separated Values）格式，存储长期复习计划：

```tsv
path	created	last_review	due	difficulty	stability	reps	lapses
algorithms/sorting.md	1705305600	1705392000	1705478400	5.2	3.5	5	0
cpp/templates.md	1705305600	1705392000	1705564800	3.8	7.2	8	1
```

**字段说明：**
- `path`: 笔记文件相对路径
- `created`: 文件创建时间（Unix 时间戳）
- `last_review`: 最后复习时间（Unix 时间戳）
- `due`: 下次复习到期时间（Unix 时间戳）
- `difficulty`: 难度值（1.0-10.0，越高越难）
- `stability`: 稳定度（天数，记忆保持时间）
- `reps`: 重复次数（复习总次数）
- `lapses`: 遗忘次数（评分为 "again" 的次数）

### 2. 会话状态 (session_YYYY-MM-DD.json)

JSON 格式，存储当天的复习会话状态：

```json
{
  "date": "2024-01-15",
  "session_start": 1705305600,
  "last_update": 1705309200,
  "total_reviews_today": 5,
  "reviewed_notes": [
    "algorithms/sorting.md",
    "cpp/templates.md",
    "math/calculus.md"
  ],
  "ratings": {
    "algorithms/sorting.md": "good",
    "cpp/templates.md": "easy",
    "math/calculus.md": "hard"
  }
}
```

**字段说明：**
- `date`: 会话日期（YYYY-MM-DD）
- `session_start`: 会话开始时间（Unix 时间戳）
- `last_update`: 最后更新时间（Unix 时间戳）
- `total_reviews_today`: 当天复习总数
- `reviewed_notes`: 已复习笔记列表
- `ratings`: 笔记评分映射

### 3. 内容哈希映射 (content_hashes.json)

JSON 格式，存储文件内容的 SimHash 值：

```json
{
  "last_updated": 1705305600,
  "file_hashes": {
    "algorithms/sorting.md": 12345678901234567890,
    "cpp/templates.md": 98765432109876543210,
    "math/calculus.md": 11111111111111111111
  }
}
```

**字段说明：**
- `last_updated`: 最后更新时间（Unix 时间戳）
- `file_hashes`: 文件路径到 SimHash 值的映射

**SimHash 用途：**
- 检测文件内容的实质性变化
- 当内容变化超过 10% 时，将笔记视为新笔记重新加入复习计划
- 使用汉明距离计算相似度

## FSRS 算法

系统使用 FSRS（Free Spaced Repetition Scheduler）算法来优化复习间隔。FSRS 是一种基于记忆科学的间隔重复算法，相比传统的 SM-2 算法更加精确。

### 核心参数

- **Stability（稳定度）**: 记忆保持的时间长度（天数）
- **Difficulty（难度）**: 笔记的学习难度（1.0-10.0）
- **Repetitions（重复次数）**: 复习总次数
- **Lapses（遗忘次数）**: 评分为 "again" 的次数

### 算法工作原理

1. **初始状态**: 新笔记使用默认参数（难度 5.0，稳定度 1.0）
2. **评分影响**:
   - `again`: 难度增加，稳定度重置，遗忘次数 +1
   - `hard`: 难度增加，稳定度小幅增长
   - `good`: 难度保持，稳定度正常增长
   - `easy`: 难度降低，稳定度大幅增长
3. **间隔计算**: 下次复习日期 = 当前日期 + 稳定度（天数）
4. **动态调整**: 根据历史表现持续优化参数

## 开发

### 运行测试

```bash
# 构建时启用测试（默认启用）
cmake .. -DBUILD_TESTS=ON
cmake --build .

# 运行所有测试
ctest

# 运行测试并显示详细输出
ctest --verbose

# 运行特定测试
ctest -R test_review_scheduler
```

### 测试覆盖

- **单元测试**: 测试各个模块的具体功能
- **属性测试**: 使用 RapidCheck 验证通用属性（每个测试至少 100 次迭代）
- **集成测试**: 测试端到端流程和模块间交互

### 代码规范

请参阅 [CONTRIBUTING.md](CONTRIBUTING.md) 了解：
- 代码风格指南
- 命名约定
- 提交规范
- Pull Request 流程

### 添加新功能

1. 在相应层创建接口（继承自 `I*` 接口）
2. 实现具体类
3. 更新模块的 `CMakeLists.txt`
4. 编写单元测试和属性测试
5. 更新文档

## 故障排除

### Windows UTF-8 问题

如果在 Windows 上看到乱码：
```cmd
chcp 65001
```

### 第三方库缺失

如果 CMake 配置时提示找不到库：
1. 检查 `third_party/json/include/nlohmann/json.hpp` 是否存在
2. 参见 `third_party/README.md` 安装说明

### 编译错误

如果遇到 C++20 特性相关错误：
- 确保编译器版本满足要求（MSVC 2019+, GCC 10+, Clang 11+）
- 检查 CMake 是否正确设置了 C++20 标准

## 性能考虑

- **文件扫描**: 使用并行遍历，跳过隐藏目录和 `.git` 目录
- **哈希计算**: 仅在文件修改时间变化时重新计算
- **内存管理**: 使用流式处理大文件，避免一次性加载
- **响应性**: 交互式命令在 100ms 内响应

## 相关文档

### 用户文档
- [使用示例](docs/USAGE_EXAMPLES.md) - 详细的使用示例和最佳实践
- [构建说明](BUILD.md) - 详细的构建步骤和故障排除

### 开发文档
- [架构文档](docs/ARCHITECTURE.md) - 系统架构和设计决策
- [贡献指南](CONTRIBUTING.md) - 如何参与项目开发
- [序列化实现](docs/SERIALIZATION_IMPLEMENTATION.md) - 数据序列化细节

### 规格文档
- [需求文档](.kiro/specs/cross-platform-review-system/requirements.md) - 详细的功能需求和验收标准
- [设计文档](.kiro/specs/cross-platform-review-system/design.md) - 架构设计和实现细节
- [任务列表](.kiro/specs/cross-platform-review-system/tasks.md) - 实现计划和进度

### 项目设置
- [项目设置](PROJECT_SETUP.md) - 项目结构和构建系统总结

## 许可证

[待定]

## 贡献

欢迎贡献！我们欢迎：
- 🐛 Bug 报告和修复
- ✨ 新功能建议和实现
- 📝 文档改进
- 🧪 测试用例添加
- 🌍 国际化支持

请参阅 [CONTRIBUTING.md](CONTRIBUTING.md) 了解详细的贡献流程。

## 致谢

- [FSRS 算法](https://github.com/open-spaced-repetition/fsrs4anki) - 间隔重复算法
- [nlohmann/json](https://github.com/nlohmann/json) - JSON 库
- [RapidCheck](https://github.com/emil-e/rapidcheck) - 属性测试框架

