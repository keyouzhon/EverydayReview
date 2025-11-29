# 设计文档

## 概述

本设计文档描述了跨平台笔记复习系统的架构和实现细节。该系统是对现有 Windows 专用工具的重大改进，采用模块化架构，支持 Linux 和 Windows 平台，提供交互式命令行界面，并实现会话状态持久化和内容变化检测功能。

系统的核心功能包括：
- 基于 FSRS 算法的间隔重复学习
- 跨平台文件系统操作
- 交互式命令行界面（类似 MySQL 客户端）
- 会话状态管理（JSON 格式）
- 基于 SimHash 的内容变化检测
- 复习统计和可视化

## 架构

### 整体架构

系统采用分层模块化架构，分为以下层次：

```
┌─────────────────────────────────────┐
│     Presentation Layer (UI)         │
│  - InteractiveShell                 │
│  - TableRenderer                    │
│  - StatisticsDisplay                │
└─────────────────────────────────────┘
              ↓
┌─────────────────────────────────────┐
│     Business Logic Layer            │
│  - ReviewScheduler (FSRS)           │
│  - SessionManager                   │
│  - ContentHashManager               │
│  - StatisticsCalculator             │
└─────────────────────────────────────┘
              ↓
┌─────────────────────────────────────┐
│     Data Access Layer               │
│  - ReviewPlanRepository             │
│  - SessionStateRepository           │
│  - HashMapRepository                │
│  - FileDiscovery                    │
└─────────────────────────────────────┘
              ↓
┌─────────────────────────────────────┐
│     Platform Abstraction Layer      │
│  - FileSystemAdapter                │
│  - ConsoleAdapter                   │
│  - TimeAdapter                      │
└─────────────────────────────────────┘
```

### 模块职责

**Presentation Layer (UI)**
- `InteractiveShell`: 处理用户命令输入和交互循环
- `TableRenderer`: 格式化表格输出，处理宽字符对齐
- `StatisticsDisplay`: 渲染统计信息和 ASCII 图表

**Business Logic Layer**
- `ReviewScheduler`: 实现 FSRS 算法，计算复习间隔
- `SessionManager`: 管理当天的复习会话状态
- `ContentHashManager`: 计算和比较文件内容哈希
- `StatisticsCalculator`: 计算复习统计指标

**Data Access Layer**
- `ReviewPlanRepository`: 读写长期复习计划（TSV 格式）
- `SessionStateRepository`: 读写会话状态（JSON 格式）
- `HashMapRepository`: 读写内容哈希映射（JSON 格式）
- `FileDiscovery`: 扫描和发现 Markdown 文件

**Platform Abstraction Layer**
- `FileSystemAdapter`: 封装平台特定的文件操作
- `ConsoleAdapter`: 封装平台特定的控制台操作
- `TimeAdapter`: 封装平台特定的时间操作

## 组件和接口

### 核心接口

```cpp
// Platform Abstraction
class IFileSystemAdapter {
public:
    virtual std::time_t GetCreationTime(const fs::path& path) = 0;
    virtual bool FileExists(const fs::path& path) = 0;
    virtual std::vector<fs::path> DiscoverMarkdownFiles(const fs::path& root) = 0;
    virtual std::string ReadFile(const fs::path& path) = 0;
};

class IConsoleAdapter {
public:
    virtual void Initialize() = 0;
    virtual void Print(const std::string& text, ConsoleColor color) = 0;
    virtual int GetCursorX() = 0;
    virtual std::string ReadLine(const std::string& prompt) = 0;
};

// Data Access
class IReviewPlanRepository {
public:
    virtual ReviewPlan Load(const fs::path& file) = 0;
    virtual void Save(const fs::path& file, const ReviewPlan& plan) = 0;
};

class ISessionStateRepository {
public:
    virtual SessionState Load(const fs::path& file) = 0;
    virtual void Save(const fs::path& file, const SessionState& state) = 0;
};

class IHashMapRepository {
public:
    virtual ContentHashMap Load(const fs::path& file) = 0;
    virtual void Save(const fs::path& file, const ContentHashMap& map) = 0;
};

// Business Logic
class IReviewScheduler {
public:
    virtual void ApplyReview(ReviewEntry& entry, ReviewRating rating, std::time_t now) = 0;
    virtual std::vector<DueItem> GetDueItems(const ReviewPlan& plan, std::time_t now) = 0;
};

class IContentHashManager {
public:
    virtual uint64_t ComputeSimHash(const std::string& content) = 0;
    virtual double CalculateSimilarity(uint64_t hash1, uint64_t hash2) = 0;
    virtual bool IsSignificantChange(uint64_t oldHash, uint64_t newHash, double threshold) = 0;
};

class IStatisticsCalculator {
public:
    virtual int CalculateStreak(const SessionState& state) = 0;
    virtual int CalculateTotalReviews(const ReviewPlan& plan) = 0;
    virtual double CalculateRetentionRate(const ReviewPlan& plan) = 0;
    virtual std::vector<int> GetReviewPressure(const ReviewPlan& plan, int days) = 0;
};

// Presentation
class IInteractiveShell {
public:
    virtual void Run() = 0;
    virtual void ExecuteCommand(const std::string& command) = 0;
};
```

## 数据模型

### ReviewEntry
```cpp
struct ReviewEntry {
    std::time_t created;
    std::time_t last_review;
    std::time_t due;
    double difficulty;      // 1.0 - 10.0
    double stability;       // days
    int reps;              // repetition count
    int lapses;            // number of "again" ratings
};
```

### SessionState
```cpp
struct SessionState {
    std::string date;                              // YYYY-MM-DD
    std::vector<std::string> reviewed_today;       // file paths
    std::map<std::string, ReviewRating> ratings;   // path -> rating
    int total_reviews_today;
    std::time_t session_start;
    std::time_t last_update;
};
```

### ContentHashMap
```cpp
struct ContentHashMap {
    std::map<std::string, uint64_t> file_hashes;  // path -> SimHash
    std::time_t last_updated;
};
```

### ReviewPlan
```cpp
struct ReviewPlan {
    std::map<std::string, ReviewEntry> entries;   // path -> entry
};
```

### StatisticsData
```cpp
struct StatisticsData {
    int consecutive_days;
    int total_reviews;
    double retention_rate;
    std::vector<int> future_pressure;  // next 7 days
};
```

## 正确性属性

*属性是指在系统的所有有效执行中都应该成立的特征或行为——本质上是关于系统应该做什么的形式化陈述。属性是人类可读规范和机器可验证正确性保证之间的桥梁。*

### 属性 1: 文件创建时间检索正确性
*对于任何* 文件，当系统获取其创建时间时，返回的时间戳应该与操作系统报告的创建时间一致（在 Windows 和 Linux 上）
**验证需求: 1.3**

### 属性 2: UTF-8 文本渲染正确性
*对于任何* UTF-8 编码的文本（包括宽字符如中文），当系统显示该文本时，应该在控制台中正确渲染而不出现乱码
**验证需求: 1.4**

### 属性 3: 命令解析和执行
*对于任何* 有效的用户命令，系统应该正确解析命令并执行相应的操作，返回格式化的结果
**验证需求: 3.2**

### 属性 4: 笔记标记接受
*对于任何* 存在的笔记和有效的难度评分（again/hard/good/easy），系统应该接受标记命令并更新笔记状态
**验证需求: 3.3**

### 属性 5: 无效命令错误处理
*对于任何* 无效的命令输入，系统应该显示有用的错误消息并保持交互式 shell 运行状态
**验证需求: 3.5**

### 属性 6: 双重状态更新一致性
*对于任何* 笔记标记操作，系统应该同时更新长期复习计划文件和当前会话状态文件
**验证需求: 4.3**

### 属性 7: 会话状态序列化往返
*对于任何* 有效的会话状态对象，序列化为 JSON 后再反序列化应该得到等价的对象
**验证需求: 4.4**

### 属性 8: 会话进度反映
*对于任何* 会话状态，显示的到期笔记列表应该排除当前会话中已复习的笔记
**验证需求: 4.5**

### 属性 9: 表格列对齐
*对于任何* 笔记列表，系统显示的表格应该具有正确对齐的列，即使包含宽字符
**验证需求: 5.1, 5.2**

### 属性 10: 颜色编码显示
*对于任何* 笔记属性（难度、稳定度等），系统应该使用颜色代码来突出显示重要信息
**验证需求: 5.3**

### 属性 11: 长文本截断对齐
*对于任何* 超过列宽的文本，系统应该用省略号截断并保持表格对齐
**验证需求: 5.4**

### 属性 12: 时间戳格式一致性
*对于任何* 时间戳，系统应该以一致的格式（YYYY-MM-DD HH:MM）显示
**验证需求: 5.5**

### 属性 13: 有效评分接受
*对于任何* 笔记和有效评分（again/hard/good/easy），系统应该接受该评分
**验证需求: 6.1**

### 属性 14: FSRS 参数更新
*对于任何* 笔记标记操作，系统应该根据评分更新笔记的 FSRS 参数（稳定度、难度、重复次数）
**验证需求: 6.2**

### 属性 15: FSRS 算法计算
*对于任何* 笔记标记操作，系统应该根据 FSRS 算法正确计算下次复习日期
**验证需求: 6.3**

### 属性 16: 批量更改持久化
*对于任何* 一系列笔记标记操作，所有更改应该持久化到复习计划文件
**验证需求: 6.4**

### 属性 17: 递归文件发现
*对于任何* 目录结构，系统应该递归发现所有 .md 扩展名的文件
**验证需求: 7.1**

### 属性 18: 新文件默认参数
*对于任何* 新发现的 Markdown 文件，系统应该以默认 FSRS 参数将其添加到复习计划
**验证需求: 7.2**

### 属性 19: 文件创建时间记录
*对于任何* 新发现的文件，系统应该将文件创建时间记录为初始复习日期
**验证需求: 7.3**

### 属性 20: 扫描幂等性
*对于任何* 已有的复习计划，重复扫描目录不应该重复添加已存在的文件
**验证需求: 7.4**

### 属性 21: 新文件计数准确性
*对于任何* 目录扫描操作，报告的新文件数量应该等于实际添加到计划中的文件数量
**验证需求: 7.5**

### 属性 22: SimHash 计算
*对于任何* Markdown 文件内容，系统应该计算其 SimHash 值
**验证需求: 8.1**

### 属性 23: 哈希相似度计算
*对于任何* 两个哈希值，系统应该正确计算它们之间的相似度差异
**验证需求: 8.3**

### 属性 24: 内容变化检测
*对于任何* 内容变化率超过 10% 的文件，系统应该将其视为新笔记并重置复习参数
**验证需求: 8.4**

### 属性 25: 哈希映射序列化往返
*对于任何* 有效的内容哈希映射对象，序列化为 JSON 后再反序列化应该得到等价的对象
**验证需求: 8.5**

### 属性 26: 内容变化通知
*对于任何* 因内容变化而被重置的文件，系统应该通知用户并保留原始复习历史
**验证需求: 8.6**

### 属性 27: 总复习次数计算
*对于任何* 复习计划，总复习次数应该等于所有笔记的重复次数之和
**验证需求: 9.2**

### 属性 28: 记忆保留率计算
*对于任何* 复习计划，记忆保留率应该根据 FSRS 参数和复习历史正确计算
**验证需求: 9.3**

### 属性 29: 复习压力预测
*对于任何* 复习计划，未来 7 天每天的到期笔记数量应该正确计算
**验证需求: 9.4**

### 属性 30: 柱状图相对表示
*对于任何* 复习压力数据，ASCII 柱状图应该使用块字符正确表示每天的相对负载
**验证需求: 9.5**

### 属性 31: 统计输出格式
*对于任何* 统计数据，输出应该包含 emoji 图标和清晰的标签以提高可读性
**验证需求: 9.6**



## 错误处理

### 文件系统错误
- **文件不存在**: 当用户指定的目录或文件不存在时，显示清晰的错误消息并提供建议
- **权限错误**: 当无法读取或写入文件时，通知用户并建议检查权限
- **磁盘空间不足**: 在保存文件前检查磁盘空间，如果不足则警告用户

### 数据解析错误
- **JSON 格式错误**: 当会话状态或哈希映射文件损坏时，创建新文件并记录警告
- **TSV 格式错误**: 当复习计划文件格式不正确时，尝试恢复可读取的条目，跳过损坏的行
- **数据类型错误**: 当字段值类型不匹配时，使用默认值并记录警告

### 用户输入错误
- **无效命令**: 显示错误消息和可用命令列表，保持 shell 运行
- **无效参数**: 提示正确的参数格式和示例
- **不存在的笔记**: 当用户尝试标记不存在的笔记时，显示错误并列出可用笔记

### 平台兼容性错误
- **API 不可用**: 当平台特定 API 失败时，回退到标准库实现
- **编码问题**: 当遇到编码错误时，尝试使用替代编码或跳过问题字符

### 错误恢复策略
1. **优雅降级**: 当某个功能失败时，系统应继续运行其他功能
2. **数据保护**: 在写入文件前创建备份，失败时恢复
3. **用户通知**: 所有错误都应该有清晰的用户可读消息
4. **日志记录**: 记录详细的错误信息用于调试（可选功能）

## 测试策略

### 单元测试

单元测试用于验证各个模块的具体功能：

**Platform Abstraction Layer**
- 测试 Windows 和 Linux 上的文件创建时间获取
- 测试控制台初始化和颜色输出
- 测试 UTF-8 编码转换

**Data Access Layer**
- 测试 TSV 文件的读写
- 测试 JSON 文件的序列化和反序列化
- 测试文件发现功能
- 测试边缘情况：空文件、损坏的文件、大文件

**Business Logic Layer**
- 测试 FSRS 算法的各个评分场景
- 测试 SimHash 计算和相似度比较
- 测试统计计算（连续天数、保留率等）
- 测试会话管理逻辑

**Presentation Layer**
- 测试命令解析
- 测试表格渲染和对齐
- 测试宽字符处理

### 属性测试

属性测试使用属性测试库（如 RapidCheck for C++）验证通用属性：

**测试库**: RapidCheck (C++ 属性测试库)
**配置**: 每个属性测试至少运行 100 次迭代

**核心属性测试**:

1. **属性 7: 会话状态序列化往返** (Property 7)
   - 生成随机会话状态对象
   - 序列化为 JSON 后反序列化
   - 验证结果与原始对象等价
   - **验证需求: 4.4**

2. **属性 15: FSRS 算法计算** (Property 15)
   - 生成随机的笔记状态和评分
   - 应用 FSRS 算法计算下次复习日期
   - 验证结果符合 FSRS 公式
   - **验证需求: 6.3**

3. **属性 20: 扫描幂等性** (Property 20)
   - 生成随机的目录结构和复习计划
   - 执行两次扫描
   - 验证第二次扫描不添加重复文件
   - **验证需求: 7.4**

4. **属性 25: 哈希映射序列化往返** (Property 25)
   - 生成随机的哈希映射对象
   - 序列化为 JSON 后反序列化
   - 验证结果与原始对象等价
   - **验证需求: 8.5**

5. **属性 24: 内容变化检测** (Property 24)
   - 生成随机的文件内容和修改
   - 计算内容变化率
   - 验证超过 10% 时触发重置
   - **验证需求: 8.4**

6. **属性 27: 总复习次数计算** (Property 27)
   - 生成随机的复习计划
   - 计算总复习次数
   - 验证等于所有笔记 reps 之和
   - **验证需求: 9.2**

7. **属性 11: 长文本截断对齐** (Property 11)
   - 生成随机长度的文本（包括宽字符）
   - 渲染为表格单元格
   - 验证截断后的宽度不超过限制
   - **验证需求: 5.4**

8. **属性 17: 递归文件发现** (Property 17)
   - 生成随机的目录树和 .md 文件
   - 执行文件发现
   - 验证所有 .md 文件都被找到
   - **验证需求: 7.1**

### 集成测试

集成测试验证模块间的交互：

- **端到端会话流程**: 启动系统 → 扫描文件 → 显示到期笔记 → 标记复习 → 保存状态 → 退出
- **跨平台兼容性**: 在 Windows 和 Linux 上运行相同的测试套件
- **数据持久化**: 验证数据在多次运行间正确保存和加载
- **交互式命令流**: 模拟用户输入一系列命令，验证系统响应

### 测试数据生成

**文件系统测试数据**:
- 创建临时目录结构
- 生成随机内容的 .md 文件
- 测试后清理临时文件

**复习计划测试数据**:
- 生成具有不同 FSRS 参数的笔记
- 创建不同到期日期的笔记
- 模拟不同复习历史

**会话状态测试数据**:
- 生成不同日期的会话
- 创建不同复习进度的会话
- 模拟跨天场景

## 实现细节

### 跨平台文件时间获取

**Windows 实现**:
```cpp
std::time_t GetCreationTime_Windows(const fs::path& path) {
    HANDLE handle = CreateFileW(path.c_str(), GENERIC_READ, 
                                FILE_SHARE_READ, nullptr, 
                                OPEN_EXISTING, 0, nullptr);
    FILETIME ft;
    GetFileTime(handle, &ft, nullptr, nullptr);
    CloseHandle(handle);
    return FileTimeToTimeT(ft);
}
```

**Linux 实现**:
```cpp
std::time_t GetCreationTime_Linux(const fs::path& path) {
    struct stat st;
    if (stat(path.c_str(), &st) == 0) {
        // Linux 使用 st_ctime (inode 变化时间) 作为创建时间的近似
        return st.st_ctime;
    }
    throw std::runtime_error("Failed to get file time");
}
```

**C++20 统一实现** (优先使用):
```cpp
std::time_t GetCreationTime(const fs::path& path) {
    auto ftime = fs::last_write_time(path);
    auto sctp = std::chrono::time_point_cast<std::chrono::system_clock::duration>(
        ftime - fs::file_time_type::clock::now() + 
        std::chrono::system_clock::now()
    );
    return std::chrono::system_clock::to_time_t(sctp);
}
```

### SimHash 算法实现

SimHash 用于检测文档相似度：

```cpp
uint64_t ComputeSimHash(const std::string& content) {
    // 1. 分词和特征提取
    std::vector<std::string> tokens = Tokenize(content);
    
    // 2. 计算每个 token 的哈希
    std::vector<int> v(64, 0);
    for (const auto& token : tokens) {
        uint64_t hash = std::hash<std::string>{}(token);
        for (int i = 0; i < 64; ++i) {
            if (hash & (1ULL << i)) {
                v[i]++;
            } else {
                v[i]--;
            }
        }
    }
    
    // 3. 生成最终哈希
    uint64_t simhash = 0;
    for (int i = 0; i < 64; ++i) {
        if (v[i] > 0) {
            simhash |= (1ULL << i);
        }
    }
    return simhash;
}

double CalculateSimilarity(uint64_t hash1, uint64_t hash2) {
    // 计算汉明距离
    uint64_t xor_result = hash1 ^ hash2;
    int hamming_distance = __builtin_popcountll(xor_result);
    // 转换为相似度百分比
    return 1.0 - (hamming_distance / 64.0);
}
```

### 交互式 Shell 实现

```cpp
void InteractiveShell::Run() {
    PrintWelcome();
    
    while (true) {
        std::string input = console_->ReadLine("review> ");
        
        if (input == "exit" || input == "quit") {
            SaveAndExit();
            break;
        }
        
        try {
            ExecuteCommand(input);
        } catch (const std::exception& e) {
            console_->Print("Error: " + std::string(e.what()), 
                          ConsoleColor::Red);
        }
    }
}

void InteractiveShell::ExecuteCommand(const std::string& cmd) {
    auto tokens = ParseCommand(cmd);
    if (tokens.empty()) return;
    
    const auto& command = tokens[0];
    
    if (command == "list" || command == "ls") {
        ShowDueNotes();
    } else if (command == "mark") {
        MarkNote(tokens);
    } else if (command == "stats") {
        ShowStatistics();
    } else if (command == "help" || command == "?") {
        ShowHelp();
    } else {
        throw std::runtime_error("Unknown command: " + command);
    }
}
```

### 会话状态 JSON 格式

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

### 内容哈希映射 JSON 格式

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

## 性能考虑

### 文件扫描优化
- 使用并行文件系统遍历（C++17 `std::execution::par`）
- 缓存目录结构，仅在必要时重新扫描
- 跳过隐藏目录和 `.git` 等版本控制目录

### 哈希计算优化
- 仅在文件修改时间变化时重新计算哈希
- 使用增量哈希更新（如果可能）
- 对大文件使用采样策略

### 内存管理
- 使用流式处理大文件，避免一次性加载到内存
- 及时释放不再使用的数据结构
- 使用智能指针管理资源

### 响应性
- 交互式命令应在 100ms 内响应
- 大型目录扫描应显示进度指示器
- 长时间操作应支持中断（Ctrl+C）

## 部署和构建

### 构建系统
使用 CMake 3.16+ 支持跨平台构建：

```cmake
cmake_minimum_required(VERSION 3.16)
project(NoteReviewSystem LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 平台特定设置
if(WIN32)
    add_compile_definitions(NOMINMAX _WIN32_WINNT=0x0601)
    add_compile_options(/utf-8)
elseif(UNIX)
    add_compile_options(-Wall -Wextra)
endif()

# 模块化构建
add_subdirectory(src/platform)
add_subdirectory(src/data)
add_subdirectory(src/business)
add_subdirectory(src/ui)

add_executable(review_system src/main.cpp)
target_link_libraries(review_system 
    platform_lib 
    data_lib 
    business_lib 
    ui_lib
)
```

### 依赖管理
- **JSON 库**: nlohmann/json (header-only)
- **属性测试**: RapidCheck
- **构建工具**: CMake 3.16+
- **编译器**: GCC 10+, Clang 11+, MSVC 2019+

### 目录结构
```
note-review-system/
├── CMakeLists.txt
├── README.md
├── src/
│   ├── main.cpp
│   ├── platform/          # 平台抽象层
│   │   ├── file_system_adapter.h
│   │   ├── file_system_adapter.cpp
│   │   ├── console_adapter.h
│   │   └── console_adapter.cpp
│   ├── data/              # 数据访问层
│   │   ├── review_plan_repository.h
│   │   ├── review_plan_repository.cpp
│   │   ├── session_state_repository.h
│   │   ├── session_state_repository.cpp
│   │   ├── hash_map_repository.h
│   │   └── hash_map_repository.cpp
│   ├── business/          # 业务逻辑层
│   │   ├── review_scheduler.h
│   │   ├── review_scheduler.cpp
│   │   ├── content_hash_manager.h
│   │   ├── content_hash_manager.cpp
│   │   ├── statistics_calculator.h
│   │   └── statistics_calculator.cpp
│   └── ui/                # 表示层
│       ├── interactive_shell.h
│       ├── interactive_shell.cpp
│       ├── table_renderer.h
│       └── table_renderer.cpp
├── include/               # 公共头文件
│   └── models.h
├── tests/                 # 测试
│   ├── unit/
│   ├── property/
│   └── integration/
└── third_party/           # 第三方库
    ├── json/
    └── rapidcheck/
```
