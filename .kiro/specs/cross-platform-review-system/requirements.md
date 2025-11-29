# 需求文档

## 简介

本文档描述了对现有 Markdown 笔记复习计划工具的改进需求。该工具当前仅支持 Windows 平台，使用命令行参数进行操作。改进后的系统将支持跨平台运行（Linux 和 Windows），采用企业级模块化架构，提供交互式命令行界面，并支持会话状态持久化，以便用户在一天内分段复习。

## 术语表

- **ReviewSystem**: 笔记复习系统，负责管理笔记的复习计划和进度
- **FSRS**: Free Spaced Repetition Scheduler，一种间隔重复算法
- **SessionState**: 会话状态，记录用户在一天内的复习进度
- **InteractiveShell**: 交互式命令行界面，类似 MySQL 客户端的交互模式
- **ReviewEntry**: 复习条目，包含笔记的复习元数据（难度、稳定度等）
- **CrossPlatform**: 跨平台，指软件能在 Linux 和 Windows 上运行
- **ModularArchitecture**: 模块化架构，将系统分解为独立的功能模块
- **SimHash**: 一种局部敏感哈希算法，用于检测文档内容的相似度
- **ContentHashMap**: 内容哈希映射，存储文件路径与其内容哈希值的键值对
- **ReviewStreak**: 连续复习天数，记录用户持续复习的天数
- **RetentionRate**: 记忆保留率，基于复习数据计算的记忆效果指标
- **ReviewPressure**: 复习压力，指未来某段时间内需要复习的笔记数量

## 需求

### 需求 1

**用户故事：** 作为一名使用不同操作系统的用户，我希望该工具能在 Linux 和 Windows 上运行，以便我可以在不同环境下使用相同的复习工具。

#### 验收标准

1. WHEN the ReviewSystem is compiled on Windows THEN the system SHALL use Windows-specific APIs for file operations where necessary
2. WHEN the ReviewSystem is compiled on Linux THEN the system SHALL use POSIX-compliant APIs for file operations
3. WHEN the ReviewSystem accesses file creation time THEN the system SHALL retrieve the correct timestamp on both Windows and Linux platforms
4. WHEN the ReviewSystem displays console output THEN the system SHALL render UTF-8 encoded text correctly on both Windows and Linux terminals
5. WHERE C++20 features are available, the ReviewSystem SHALL use standard library features to achieve cross-platform compatibility without conditional compilation

### 需求 2

**用户故事：** 作为一名开发者，我希望系统采用企业级模块化架构，以便代码易于维护、测试和扩展。

#### 验收标准

1. WHEN the ReviewSystem is organized THEN the system SHALL separate concerns into distinct modules for data access, business logic, presentation, and utilities
2. WHEN a module is modified THEN the system SHALL ensure changes do not require modifications to unrelated modules
3. WHEN the ReviewSystem initializes THEN the system SHALL load modules through well-defined interfaces
4. WHEN new functionality is added THEN the system SHALL allow extension through new modules without modifying existing core modules
5. WHEN the ReviewSystem is built THEN the system SHALL organize source files into separate directories by module (e.g., core, data, ui, utils)

### 需求 3

**用户故事：** 作为一名用户，我希望通过交互式命令行界面操作系统，以便我可以方便地标记复习进度和查看复习计划。

#### 验收标准

1. WHEN the ReviewSystem starts THEN the system SHALL display a welcome message and enter an interactive command prompt
2. WHEN the user enters a command THEN the system SHALL parse and execute the command, displaying results in a formatted table
3. WHEN the user marks a note as reviewed THEN the system SHALL accept the note identifier and difficulty rating through interactive commands
4. WHEN the user requests to view due notes THEN the system SHALL display a formatted table with note information
5. WHEN the user enters an invalid command THEN the system SHALL display a helpful error message and remain in the interactive shell
6. WHEN the user enters "help" or "?" THEN the system SHALL display available commands and their usage
7. WHEN the user enters "exit" or "quit" THEN the system SHALL save the current state and terminate gracefully

### 需求 4

**用户故事：** 作为一名用户，我希望系统能记录我在一天内的复习进度，以便我可以分段复习并在每次运行时看到最新的复习状态。

#### 验收标准

1. WHEN the ReviewSystem starts for the first time in a day THEN the system SHALL create a new session state file in JSON format with the current date
2. WHEN the ReviewSystem starts and a session state file for the current day exists THEN the system SHALL load the existing session state
3. WHEN the user marks a note as reviewed THEN the system SHALL update both the long-term review plan and the current session state
4. WHEN the ReviewSystem saves session state THEN the system SHALL persist the data in JSON format to the session state file
5. WHEN the ReviewSystem displays due notes THEN the system SHALL reflect the current session's review progress
6. WHEN a new day begins THEN the system SHALL create a new session state file and archive or ignore the previous day's session
7. WHEN the session state file is corrupted or invalid THEN the system SHALL create a new session state and log a warning

### 需求 5

**用户故事：** 作为一名用户，我希望系统提供清晰的表格输出，以便我可以快速了解需要复习的笔记及其属性。

#### 验收标准

1. WHEN the ReviewSystem displays a list of notes THEN the system SHALL format the output as a table with aligned columns
2. WHEN the table contains wide-character text (e.g., Chinese) THEN the system SHALL calculate column widths correctly to prevent misalignment
3. WHEN the ReviewSystem displays note properties THEN the system SHALL use color coding to highlight important information (e.g., difficulty, due date)
4. WHEN the table is too wide for the terminal THEN the system SHALL truncate long text with ellipsis while maintaining alignment
5. WHEN the ReviewSystem displays timestamps THEN the system SHALL format dates in a consistent, readable format (YYYY-MM-DD HH:MM)

### 需求 6

**用户故事：** 作为一名用户，我希望通过简单的命令标记笔记的复习难度，以便系统能根据我的反馈调整复习计划。

#### 验收标准

1. WHEN the user marks a note with a difficulty rating THEN the system SHALL accept ratings of "again", "hard", "good", or "easy"
2. WHEN the user provides a difficulty rating THEN the system SHALL update the note's FSRS parameters (stability, difficulty, repetitions)
3. WHEN the user marks a note THEN the system SHALL calculate the next review date based on the FSRS algorithm
4. WHEN the user marks multiple notes in a session THEN the system SHALL persist all changes to the review plan file
5. WHEN the user marks a note that does not exist THEN the system SHALL display an error message and continue operation

### 需求 7

**用户故事：** 作为一名用户，我希望系统能自动发现新的 Markdown 文件，以便我不需要手动添加新笔记到复习计划中。

#### 验收标准

1. WHEN the ReviewSystem scans the notes directory THEN the system SHALL recursively discover all files with the .md extension
2. WHEN a new Markdown file is discovered THEN the system SHALL add it to the review plan with default FSRS parameters
3. WHEN the ReviewSystem discovers new files THEN the system SHALL record the file creation time as the initial review date
4. WHEN the ReviewSystem scans the directory THEN the system SHALL skip files that are already in the review plan
5. WHEN the ReviewSystem completes a scan THEN the system SHALL report the number of new files added

### 需求 8

**用户故事：** 作为一名用户，我希望系统能通过内容哈希检测笔记的实质性修改，以便将大幅修改的笔记视为新笔记重新加入复习计划。

#### 验收标准

1. WHEN the ReviewSystem scans the notes directory THEN the system SHALL compute a SimHash value for each Markdown file's content
2. WHEN the ReviewSystem initializes THEN the system SHALL create or load a JSON file mapping file paths to their content hash values
3. WHEN the ReviewSystem compares a file's current hash with its stored hash THEN the system SHALL calculate the similarity difference
4. WHEN a file's content change rate exceeds 10 percent THEN the system SHALL treat the file as a new note and reset its review parameters
5. WHEN the ReviewSystem updates a file's hash THEN the system SHALL persist the new hash value to the hash mapping file
6. WHEN a file is treated as new due to content changes THEN the system SHALL notify the user and record the original review history separately

### 需求 9

**用户故事：** 作为一名用户，我希望查看复习统计信息和热力图，以便获得成就感并了解未来的复习压力。

#### 验收标准

1. WHEN the user enters a statistics command THEN the system SHALL display the current consecutive review streak in days
2. WHEN the user requests statistics THEN the system SHALL calculate and display the total number of reviews completed
3. WHEN the user views statistics THEN the system SHALL compute and display the memory retention rate as a percentage
4. WHEN the user requests a review pressure forecast THEN the system SHALL display an ASCII bar chart showing the number of due notes for the next 7 days
5. WHEN the ReviewSystem displays the bar chart THEN the system SHALL use block characters to represent the relative review load for each day
6. WHEN the user views statistics THEN the system SHALL format the output with emoji icons and clear labels for readability
