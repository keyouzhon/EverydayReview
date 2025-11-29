# Ar
chitecture Documentation

## Overview

This document describes the architecture of the Cross-Platform Markdown Note Review System. The system is designed using a layered modular architecture that promotes separation of concerns, testability, and maintainability.

## Design Principles

### 1. Separation of Concerns
Each layer has a specific responsibility and depends only on layers below it.

### 2. Dependency Inversion
High-level modules depend on abstractions (interfaces), not concrete implementations.

### 3. Single Responsibility
Each class and module has one clear purpose.

### 4. Open/Closed Principle
The system is open for extension but closed for modification through interface-based design.

### 5. Cross-Platform Compatibility
Platform-specific code is isolated in the Platform Abstraction Layer.

## Layered Architecture

The system consists of four distinct layers:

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
└─────────────────────────────────────┘
```

## Layer Details

### Platform Abstraction Layer

**Purpose**: Isolate platform-specific code and provide uniform interfaces for cross-platform operations.

**Components**:

#### FileSystemAdapter
- **Interface**: `IFileSystemAdapter`
- **Responsibilities**:
  - File creation time retrieval (Windows API vs POSIX)
  - File existence checks
  - Markdown file discovery
  - File content reading
- **Platform Implementations**:
  - Windows: Uses `CreateFileW`, `GetFileTime` APIs
  - Linux: Uses `stat` system call
  - C++20: Uses `std::filesystem` (preferred)

#### ConsoleAdapter
- **Interface**: `IConsoleAdapter`
- **Responsibilities**:
  - Console initialization (UTF-8 support)
  - Colored text output
  - Cursor position management
  - User input reading
- **Platform Implementations**:
  - Windows: Uses Windows Console API with UTF-8 code page
  - Linux: Uses ANSI escape codes

**Key Design Decisions**:
- Prefer C++20 standard library when available
- Fall back to platform-specific APIs when necessary
- All platform differences hidden behind interfaces

### Data Access Layer

**Purpose**: Handle all data persistence and retrieval operations.

**Components**:

#### ReviewPlanRepository
- **Interface**: `IReviewPlanRepository`
- **Responsibilities**:
  - Load/save review plan from/to TSV format
  - Parse TSV columns (path, created, last_review, due, difficulty, stability, reps, lapses)
  - Handle file format errors gracefully
- **Data Format**: Tab-separated values (TSV)

#### SessionStateRepository
- **Interface**: `ISessionStateRepository`
- **Responsibilities**:
  - Load/save session state from/to JSON format
  - Serialize/deserialize session data
  - Handle JSON parsing errors
- **Data Format**: JSON with nlohmann/json library

#### HashMapRepository
- **Interface**: `IHashMapRepository`
- **Responsibilities**:
  - Load/save content hash mappings
  - Maintain file path to SimHash mappings
  - Track last update timestamp
- **Data Format**: JSON

#### FileDiscovery
- **Responsibilities**:
  - Recursively scan directories for .md files
  - Skip hidden directories and version control folders
  - Return list of discovered file paths
- **Optimization**: Parallel directory traversal when possible

**Key Design Decisions**:
- TSV for review plan: human-readable, easy to edit manually
- JSON for session state and hashes: structured data, easy parsing
- Repository pattern: abstracts data storage details from business logic

### Business Logic Layer

**Purpose**: Implement core application logic and algorithms.

**Components**:

#### ReviewScheduler
- **Interface**: `IReviewScheduler`
- **Responsibilities**:
  - Implement FSRS (Free Spaced Repetition Scheduler) algorithm
  - Calculate stability and difficulty based on review ratings
  - Compute next review dates
  - Collect due items for review
- **Algorithm**: FSRS with configurable parameters
- **Ratings**: again, hard, good, easy

#### SessionManager
- **Interface**: `ISessionManager`
- **Responsibilities**:
  - Detect first run of the day
  - Load/create session state for current date
  - Track reviewed notes within session
  - Handle cross-day transitions
  - Synchronize session state with review plan
- **State Management**: Date-based session files

#### ContentHashManager
- **Interface**: `IContentHashManager`
- **Responsibilities**:
  - Compute SimHash for file content
  - Calculate similarity between hashes (Hamming distance)
  - Detect significant content changes (>10% threshold)
  - Update hash mappings
- **Algorithm**: SimHash with 64-bit hash values

#### StatisticsCalculator
- **Interface**: `IStatisticsCalculator`
- **Responsibilities**:
  - Calculate consecutive review streak
  - Compute total review count
  - Calculate memory retention rate
  - Predict future review pressure (7-day forecast)
- **Metrics**: Based on FSRS parameters and review history

**Key Design Decisions**:
- FSRS algorithm for scientifically-backed spaced repetition
- SimHash for efficient content similarity detection
- Session-based progress tracking for flexible review sessions

### Presentation Layer

**Purpose**: Handle user interaction and output formatting.

**Components**:

#### InteractiveShell
- **Interface**: `IInteractiveShell`
- **Responsibilities**:
  - Implement REPL (Read-Eval-Print Loop)
  - Parse user commands
  - Execute commands and display results
  - Handle errors gracefully
  - Provide help and command completion
- **Commands**: list, mark, stats, scan, help, exit
- **Design Pattern**: Command pattern for extensibility

#### TableRenderer
- **Interface**: `ITableRenderer`
- **Responsibilities**:
  - Format data as aligned tables
  - Handle wide characters (Chinese, Japanese, etc.)
  - Calculate display widths correctly
  - Truncate long text with ellipsis
  - Apply color coding
- **Challenge**: UTF-8 wide character width calculation

#### StatisticsDisplay
- **Responsibilities**:
  - Render statistics with emoji icons
  - Generate ASCII bar charts
  - Format review pressure visualization
  - Display streak and retention metrics
- **Visualization**: Block characters for bar charts

**Key Design Decisions**:
- Interactive shell similar to MySQL client for familiar UX
- Proper wide character handling for international users
- Color coding for visual clarity
- ASCII art for terminal-based visualization

## Data Flow

### Startup Sequence

1. **Platform Initialization**
   - ConsoleAdapter initializes UTF-8 support
   - FileSystemAdapter prepares file operations

2. **Data Loading**
   - ReviewPlanRepository loads existing review plan
   - SessionStateRepository loads or creates today's session
   - HashMapRepository loads content hash mappings

3. **File Discovery**
   - FileDiscovery scans for .md files
   - ContentHashManager checks for content changes
   - New files added to review plan with default parameters

4. **Interactive Shell**
   - InteractiveShell displays welcome message
   - Enters command loop

### Review Flow

1. **List Command**
   - ReviewScheduler identifies due notes
   - SessionManager filters out already-reviewed notes
   - TableRenderer formats and displays results

2. **Mark Command**
   - Parse file path and rating
   - ReviewScheduler updates FSRS parameters
   - SessionManager records review in session
   - Both repositories persist changes

3. **Stats Command**
   - StatisticsCalculator computes metrics
   - StatisticsDisplay renders visualization
   - ConsoleAdapter outputs formatted results

### Shutdown Sequence

1. **Save State**
   - SessionStateRepository saves current session
   - ReviewPlanRepository saves updated plan
   - HashMapRepository saves hash mappings

2. **Cleanup**
   - Close file handles
   - Release resources
   - Exit gracefully

## Key Algorithms

### FSRS Algorithm

The Free Spaced Repetition Scheduler algorithm optimizes review intervals based on memory science.

**Parameters**:
- `S` (Stability): Time until memory retention drops to 90%
- `D` (Difficulty): Inherent difficulty of the material (1-10)
- `R` (Repetitions): Number of successful reviews
- `L` (Lapses): Number of times forgotten

**Update Rules**:
```
Rating: again
  D' = D + 1
  S' = S * 0.5
  L' = L + 1

Rating: hard
  D' = D + 0.5
  S' = S * 1.2

Rating: good
  D' = D
  S' = S * 2.5

Rating: easy
  D' = max(1, D - 0.5)
  S' = S * 4.0
```

**Next Review Date**:
```
next_due = current_date + S' (days)
```

### SimHash Algorithm

SimHash detects content similarity using locality-sensitive hashing.

**Steps**:
1. **Tokenization**: Split content into words/tokens
2. **Hash Calculation**: Compute hash for each token
3. **Feature Vector**: Build 64-bit feature vector
   - For each bit position, increment if token hash has bit set, decrement otherwise
4. **Final Hash**: Set bit to 1 if feature vector position is positive, 0 otherwise

**Similarity Calculation**:
```
hamming_distance = popcount(hash1 XOR hash2)
similarity = 1 - (hamming_distance / 64)
```

**Change Detection**:
- If similarity < 90%, treat as new content
- Reset review parameters for significantly changed files

## Error Handling Strategy

### Layered Error Handling

Each layer handles errors appropriate to its level:

**Platform Layer**:
- File not found → throw `std::runtime_error`
- Permission denied → throw `std::runtime_error`
- API failures → log and throw

**Data Layer**:
- Parse errors → skip invalid entries, log warning
- Missing files → create with defaults
- Corrupted JSON → create new file, backup old

**Business Layer**:
- Invalid parameters → use defaults
- Calculation errors → log and continue
- State inconsistencies → attempt recovery

**Presentation Layer**:
- Invalid commands → display error message, continue
- Display errors → fallback to simple format
- User input errors → prompt for correction

### Recovery Strategies

1. **Graceful Degradation**: Continue operation with reduced functionality
2. **Default Values**: Use sensible defaults when data is missing
3. **Data Backup**: Create backups before destructive operations
4. **User Notification**: Inform user of issues with clear messages
5. **Logging**: Record errors for debugging (optional feature)

## Testing Strategy

### Unit Testing

Each component has dedicated unit tests:

**Platform Layer Tests**:
- File time retrieval on Windows and Linux
- UTF-8 console output
- Wide character handling

**Data Layer Tests**:
- TSV parsing and serialization
- JSON serialization round-trips
- File discovery with various directory structures

**Business Layer Tests**:
- FSRS algorithm calculations
- SimHash computation and similarity
- Session state management
- Statistics calculations

**Presentation Layer Tests**:
- Command parsing
- Table rendering with wide characters
- Statistics visualization

### Property-Based Testing

Using RapidCheck for property verification:

**Properties Tested**:
- Serialization round-trips (JSON, TSV)
- FSRS algorithm correctness
- SimHash similarity properties
- Table alignment invariants
- File discovery completeness

**Configuration**:
- Minimum 100 iterations per property
- Random input generation
- Shrinking for minimal counterexamples

### Integration Testing

End-to-end scenarios:
- Complete review session workflow
- Cross-day session transitions
- File discovery and content change detection
- Multi-command sequences

## Performance Considerations

### File System Operations

**Optimizations**:
- Parallel directory traversal using C++17 execution policies
- Skip hidden directories (.git, .svn, etc.)
- Cache directory structure between scans
- Only rescan when modification time changes

**Trade-offs**:
- Memory vs. speed: Cache file list in memory
- Accuracy vs. performance: Check modification times before rehashing

### Hash Calculations

**Optimizations**:
- Only recompute hash when file modified time changes
- Use 64-bit hash for balance of collision resistance and speed
- Tokenization optimized for Markdown format

**Complexity**:
- SimHash computation: O(n) where n = number of tokens
- Similarity check: O(1) with bitwise XOR and popcount

### Memory Management

**Strategies**:
- Stream large files instead of loading entirely
- Use move semantics for large data structures
- Smart pointers for automatic resource management
- Release session data after save

### Response Time Goals

- Command execution: < 100ms for interactive feel
- File scan: < 1s for typical note collections (< 1000 files)
- Statistics calculation: < 50ms
- Table rendering: < 10ms

## Extension Points

### Adding New Commands

1. Add command handler in `InteractiveShell`
2. Implement command logic using existing services
3. Add help text
4. Write unit tests

### Adding New Statistics

1. Add calculation method to `StatisticsCalculator`
2. Update `StatisticsDisplay` for visualization
3. Add property tests for correctness

### Supporting New Platforms

1. Implement platform-specific adapters
2. Add conditional compilation in CMake
3. Test on target platform
4. Update documentation

### Custom Review Algorithms

1. Implement `IReviewScheduler` interface
2. Provide algorithm-specific parameters
3. Inject custom scheduler at startup
4. Compare results with FSRS baseline

## Dependencies

### External Libraries

**nlohmann/json**:
- Purpose: JSON parsing and serialization
- Type: Header-only
- License: MIT
- Usage: Session state and hash map persistence

**RapidCheck**:
- Purpose: Property-based testing
- Type: Library
- License: BSD-2-Clause
- Usage: Test suite only (optional)

### Standard Library Requirements

**C++20 Features Used**:
- `std::filesystem`: Cross-platform file operations
- `std::chrono`: Time handling
- `std::optional`: Optional values
- `std::string_view`: Efficient string handling
- Concepts: Interface constraints (future enhancement)

### Platform APIs

**Windows**:
- `windows.h`: File time, console operations
- `CreateFileW`, `GetFileTime`: File metadata
- Console API: UTF-8 and color support

**Linux**:
- `<sys/stat.h>`: File metadata
- `<unistd.h>`: POSIX operations
- ANSI escape codes: Terminal colors

## Build System

### CMake Structure

**Top-Level CMakeLists.txt**:
- Sets C++20 standard
- Configures platform-specific options
- Defines module dependencies
- Manages third-party libraries

**Module CMakeLists.txt**:
- Each layer has its own CMakeLists.txt
- Builds static libraries
- Declares dependencies
- Exports include directories

**Dependency Graph**:
```
review_system (executable)
    ↓
ui_lib
    ↓
business_lib
    ↓
data_lib
    ↓
platform_lib
```

### Compiler Flags

**Windows (MSVC)**:
- `/std:c++20`: C++20 standard
- `/utf-8`: UTF-8 source and execution
- `NOMINMAX`: Prevent min/max macros
- `_WIN32_WINNT=0x0601`: Windows 7+

**Linux (GCC/Clang)**:
- `-std=c++20`: C++20 standard
- `-Wall -Wextra`: Enable warnings
- `-pthread`: Thread support

## Future Enhancements

### Potential Improvements

**Features**:
- Web-based UI for remote access
- Mobile companion app
- Cloud synchronization
- Collaborative review sessions
- Plugin system for custom algorithms
- Export to Anki format

**Technical**:
- Async I/O for better performance
- Database backend option (SQLite)
- Configuration file support
- Logging framework integration
- Metrics and telemetry
- Internationalization (i18n)

**Algorithms**:
- Machine learning for personalized scheduling
- Content analysis for automatic difficulty estimation
- Spaced repetition optimization based on user patterns

### Architectural Considerations

**Scalability**:
- Current design handles thousands of notes efficiently
- For larger collections, consider:
  - Database backend
  - Indexed search
  - Lazy loading

**Maintainability**:
- Interface-based design allows easy component replacement
- Comprehensive test suite ensures correctness
- Clear separation of concerns simplifies debugging

**Extensibility**:
- Plugin architecture for custom features
- Event system for cross-component communication
- Configuration system for user preferences

## Conclusion

The architecture balances simplicity with extensibility, providing a solid foundation for a cross-platform spaced repetition system. The layered design ensures maintainability while the interface-based approach enables testing and future enhancements.

For implementation details, see the [Design Document](../.kiro/specs/cross-platform-review-system/design.md).

For requirements and acceptance criteria, see the [Requirements Document](../.kiro/specs/cross-platform-review-system/requirements.md).
