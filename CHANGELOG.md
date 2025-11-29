# 更新日志

## 2024-01-27 - 优化版本

### 主要改进

#### 1. 自动扫描当前目录
- ✅ **改进前**: 程序默认只扫描 `./notes` 子目录
- ✅ **改进后**: 程序自动扫描 `.exe` 所在目录及所有子目录
- 📁 **使用方式**: 将 `review_system.exe` 复制到笔记文件夹中直接运行
- 💾 **数据存储**: 在当前目录创建 `.review_data` 隐藏文件夹存储复习数据

#### 2. 改进表格对齐
- ✅ **改进前**: 中文字符宽度计算不准确，导致表格错位
- ✅ **改进后**: 正确识别 CJK 字符（中文、日文、韩文）为双宽字符
- 📊 **效果**: 表格列对齐正确，支持中英文混合显示

#### 2.1 修复中文文件名显示
- ✅ **改进前**: 中文文件名显示为乱码（如 `���Ĳ���.md`）
- ✅ **改进后**: 正确显示中文文件名（如 `中文测试.md`）
- 🔧 **技术**: Windows 平台使用 `WideCharToMultiByte` 转换路径为 UTF-8

#### 2.2 改进字符宽度计算精度
- ✅ **改进前**: 使用字节范围判断CJK字符，可能不够精确
- ✅ **改进后**: 解码UTF-8为Unicode码点，精确判断East Asian Width属性
- 📊 **覆盖范围**:
  - CJK统一表意文字 (U+4E00-U+9FFF)
  - CJK兼容表意文字 (U+F900-U+FAFF)
  - CJK扩展A (U+3400-U+4DBF)
  - 平假名 (U+3040-U+309F)
  - 片假名 (U+30A0-U+30FF)
  - 谚文音节 (U+AC00-U+D7AF)
  - 全角字符 (U+FF00-U+FFEF)

#### 2.3 修复框线对齐问题
- ✅ **改进前**: 使用Unicode框线字符（╔═╗），在某些终端显示宽度不一致
- ✅ **改进后**: 使用标准ASCII字符（+-|），保证100%兼容性
- 🔧 **原因**: Unicode框线字符和Emoji在不同终端的显示宽度不可预测
- 📊 **效果**: 框线在所有终端都能完美对齐

#### 3. 智能目录跳过
- ✅ 自动跳过以下目录，避免扫描无关文件：
  - 隐藏目录（以 `.` 开头）
  - 构建目录（`build`, `bin`, `obj`, `Debug`, `Release`）
  - 版本控制（`.git`, `.svn`）
  - 依赖目录（`node_modules`, `__pycache__`）

### 技术细节

#### 表格渲染改进
```cpp
// 改进的 CJK 字符检测
bool is_cjk = (c1 >= 0xE3 && c1 <= 0xE9) ||  // 大部分 CJK 范围
              (c1 == 0xEA && c2 >= 0xB0) ||   // 韩文
              (c1 == 0xEF && c2 >= 0xBC);     // 全角字符
```

#### 目录扫描改进
```cpp
// 默认扫描当前目录
args.notes_dir = fs::current_path();
args.data_dir = current / ".review_data";  // 隐藏数据目录
```

### 使用示例

#### Windows
```cmd
REM 1. 复制程序到笔记目录
copy build\Release\review_system.exe D:\MyNotes\

REM 2. 进入笔记目录
cd D:\MyNotes

REM 3. 运行程序（自动扫描当前目录）
review_system.exe
```

#### Linux
```bash
# 1. 复制程序到笔记目录
cp build/review_system ~/Documents/notes/

# 2. 进入笔记目录
cd ~/Documents/notes

# 3. 运行程序（自动扫描当前目录）
./review_system
```

### 部署工具

新增了便捷的部署脚本：

- **Windows**: `deploy.bat` - 交互式部署工具
- **Linux**: `deploy.sh` - 交互式部署工具

使用方法：
```cmd
REM Windows
deploy.bat

# Linux
chmod +x deploy.sh
./deploy.sh
```

### 测试结果

所有 12 个单元测试通过：
- ✅ PlatformTest - 平台抽象层
- ✅ UTF8RenderingTest - UTF-8 渲染
- ✅ SerializationTest - 序列化
- ✅ DataAccessTest - 数据访问
- ✅ ReviewSchedulerTest - FSRS 算法
- ✅ ContentHashTest - 内容哈希
- ✅ SessionManagerTest - 会话管理
- ✅ StatisticsCalculatorTest - 统计计算
- ✅ TableRendererTest - 表格渲染
- ✅ StatisticsDisplayTest - 统计显示
- ✅ InteractiveShellTest - 交互式 Shell
- ✅ ApplicationTest - 应用集成

### 文档更新

- 📝 更新 `README.md` - 添加使用说明
- 📝 更新 `docs/USAGE_EXAMPLES.md` - 添加详细示例
- 📝 新增 `deploy.bat` 和 `deploy.sh` - 部署脚本
- 📝 新增 `CHANGELOG.md` - 更新日志

### 下一步计划

- [ ] 添加配置文件支持（自定义 FSRS 参数）
- [ ] 添加导出功能（导出复习统计为 CSV）
- [ ] 添加图形界面版本（可选）
- [ ] 支持更多文件格式（.txt, .org 等）

---

## 反馈与建议

如有问题或建议，请提交 Issue 或 Pull Request。
