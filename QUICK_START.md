# 快速开始指南

## 5 分钟上手

### 第一步：编译程序

```cmd
REM Windows
mkdir build
cd build
cmake .. -G "Visual Studio 16 2019" -A x64
cmake --build . --config Release
```

编译完成后，可执行文件位于 `build\Release\review_system.exe`

### 第二步：部署到笔记目录

**方法 1: 使用部署脚本（推荐）**
```cmd
deploy.bat
```
按提示输入笔记目录路径即可。

**方法 2: 手动复制**
```cmd
copy build\Release\review_system.exe D:\MyNotes\
```

### 第三步：运行程序

```cmd
cd D:\MyNotes
review_system.exe
```

程序会自动：
1. 扫描当前目录及所有子目录的 `.md` 文件
2. 创建 `.review_data` 文件夹存储复习数据
3. 进入交互式界面

### 第四步：开始复习

```
review> list
显示所有到期的笔记

review> mark 1 good
标记第 1 个笔记为 "good"（正常回忆）

review> stats
查看复习统计

review> help
查看所有命令

review> exit
保存并退出
```

## 评分说明

- **again (1)**: 完全忘记 → 明天再复习
- **hard (2)**: 勉强记起 → 2-3 天后复习
- **good (3)**: 正常回忆 → 7-10 天后复习
- **easy (4)**: 轻松回忆 → 30+ 天后复习

## 常见问题

### Q: 程序找不到我的 markdown 文件？
A: 确保：
1. 你在包含 `.md` 文件的目录中运行程序
2. 文件扩展名是 `.md`（不是 `.markdown` 或其他）
3. 文件不在隐藏目录中（如 `.git`）

### Q: 表格显示错位？
A: 已修复！新版本正确处理中文等宽字符。

### Q: 数据存储在哪里？
A: 在运行目录的 `.review_data` 文件夹中：
- `review_plan.tsv` - 长期复习计划
- `session_YYYY-MM-DD.json` - 每日会话状态
- `content_hashes.json` - 内容哈希（用于检测修改）

### Q: 可以在多台电脑上使用吗？
A: 可以！使用 Git 同步：
```cmd
git add .review_data/
git commit -m "Update review progress"
git push
```

### Q: 如何备份数据？
A: 复制 `.review_data` 文件夹即可：
```cmd
xcopy /E /I .review_data .review_data_backup
```

## 进阶使用

### 指定不同的笔记目录
```cmd
review_system.exe --notes "D:\OtherNotes"
```

### 指定不同的数据目录
```cmd
review_system.exe --data "D:\ReviewData"
```

### 查看帮助
```cmd
review_system.exe --help
```

## 更多信息

- 📖 [完整文档](README.md)
- 📚 [使用示例](docs/USAGE_EXAMPLES.md)
- 🏗️ [架构设计](docs/ARCHITECTURE.md)
- 🔧 [构建说明](BUILD.md)
- 📝 [更新日志](CHANGELOG.md)

---

**祝你学习愉快！🎉**
