# Usage Examples

This document provides practical examples of using the Cross-Platform Markdown Note Review System.

## Basic Workflow

### First Time Setup

**重要**: 将 `review_system.exe` 复制到你的笔记文件夹中，程序会自动扫描当前目录及所有子目录。

```bash
# 1. 将程序复制到笔记目录
# Windows:
copy build\Release\review_system.exe D:\MyNotes\
cd D:\MyNotes

# Linux:
cp build/review_system ~/Documents/notes/
cd ~/Documents/notes

# 2. 启动复习系统（会自动扫描当前目录）
./review_system
```

Output:
```
╔════════════════════════════════════════════════════════════╗
║     Note Review System - Cross-Platform Edition           ║
║     Modular Architecture with FSRS Algorithm              ║
╚════════════════════════════════════════════════════════════╝

[INFO] System initialized successfully
[INFO] Notes directory: D:\MyNotes
[INFO] Data directory: D:\MyNotes\.review_data

📁 Scanning directory: D:\MyNotes

✓ Found 42 markdown file(s)

╔═══════════════════════════════════════════════════════════╗
║                                                           ║
║          📚 Note Review System                            ║
║                                                           ║
║          Cross-Platform Spaced Repetition Tool            ║
║                                                           ║
╚═══════════════════════════════════════════════════════════╝

Type 'help' or '?' for available commands.

review>
```

### Daily Review Session

```
review> list

┌─────────────────────────────────────┬────────────┬──────────┬──────────┐
│ File                                │ Difficulty │ Stability│ Due Date │
├─────────────────────────────────────┼────────────┼──────────┼──────────┤
│ algorithms/sorting.md               │ 5.2        │ 3.5 days │ Today    │
│ cpp/templates.md                    │ 3.8        │ 7.2 days │ Today    │
│ math/calculus.md                    │ 6.5        │ 2.1 days │ Today    │
└─────────────────────────────────────┴────────────┴──────────┴──────────┘

3 notes due for review
```

### Marking Notes as Reviewed

```
review> mark algorithms/sorting.md good
✅ Marked algorithms/sorting.md as reviewed (good)
📅 Next review: 2024-01-23 (8.8 days)

review> mark cpp/templates.md easy
✅ Marked cpp/templates.md as reviewed (easy)
📅 Next review: 2024-01-30 (28.8 days)

review> mark math/calculus.md hard
✅ Marked math/calculus.md as reviewed (hard)
📅 Next review: 2024-01-18 (2.5 days)

review> list
✨ All caught up! No notes due for review.
```

### Viewing Statistics

```
review> stats

📊 Review Statistics
━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━

📅 Consecutive Days: 5 days
📝 Total Reviews: 127
🧠 Memory Retention: 87.3%

📈 Review Pressure (Next 7 Days)
━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━

Mon ████████████████████ 20
Tue ██████████ 10
Wed ████████████ 12
Thu ████████ 8
Fri ██████ 6
Sat ████ 4
Sun ██ 2
```

### Exiting

```
review> exit
💾 Saving session state...
👋 Goodbye! Keep up the great work!
```

## Advanced Usage

### Scanning for New Files

If you add new Markdown files to your notes directory:

```
review> scan
🔍 Scanning for Markdown files...
✅ Found 45 notes (3 new)
📝 Added 3 new notes to review plan:
  - projects/new-project.md
  - learning/rust-basics.md
  - ideas/app-concept.md
```

### Understanding Ratings

#### "again" - Completely Forgot
Use when you don't remember the content at all.

```
review> mark difficult-topic.md again
✅ Marked difficult-topic.md as reviewed (again)
⚠️  Difficulty increased: 5.0 → 6.0
📅 Next review: Tomorrow (1.0 days)
```

**Effect**:
- Difficulty increases
- Stability resets to minimum
- Lapse count increases
- Very short interval until next review

#### "hard" - Barely Remembered
Use when you struggled to recall the content.

```
review> mark tricky-concept.md hard
✅ Marked tricky-concept.md as reviewed (hard)
📊 Difficulty increased: 4.5 → 5.0
📅 Next review: 2024-01-18 (2.5 days)
```

**Effect**:
- Difficulty increases slightly
- Stability increases minimally
- Shorter interval than "good"

#### "good" - Normal Recall
Use when you remembered the content with normal effort.

```
review> mark standard-note.md good
✅ Marked standard-note.md as reviewed (good)
📅 Next review: 2024-01-25 (10.0 days)
```

**Effect**:
- Difficulty stays the same
- Stability increases normally
- Standard interval growth

#### "easy" - Effortless Recall
Use when you remembered the content instantly and effortlessly.

```
review> mark easy-topic.md easy
✅ Marked easy-topic.md as reviewed (easy)
📉 Difficulty decreased: 5.0 → 4.5
📅 Next review: 2024-02-15 (40.0 days)
```

**Effect**:
- Difficulty decreases
- Stability increases significantly
- Much longer interval until next review

## Content Change Detection

The system automatically detects when notes have been significantly modified.

### Scenario: Major Content Update

```
# You significantly rewrite a note file
# Next time you run the system:

review> scan
🔍 Scanning for Markdown files...
✅ Found 42 notes
🔄 Content changed significantly:
  - algorithms/sorting.md (similarity: 75%)
    Previous review history archived
    Reset to new note status
```

**What Happens**:
- SimHash detects >10% content change
- Note is treated as new content
- Review parameters reset to defaults
- Original review history is preserved separately

### Scenario: Minor Edits

```
# You fix typos or add small clarifications
# System recognizes it's still the same content:

review> scan
🔍 Scanning for Markdown files...
✅ Found 42 notes
✨ All notes up to date (no significant changes)
```

**What Happens**:
- SimHash detects <10% content change
- Review schedule continues unchanged
- No disruption to learning progress

## Session Management

### Multiple Sessions Per Day

You can review notes in multiple sessions throughout the day:

**Morning Session**:
```
review> list
5 notes due for review

review> mark note1.md good
review> mark note2.md easy
review> exit
💾 Saving session state...
```

**Evening Session** (same day):
```
review> list
3 notes due for review
(note1.md and note2.md are not shown - already reviewed today)

review> mark note3.md good
review> mark note4.md hard
review> mark note5.md good
review> exit
```

### Cross-Day Transitions

The system automatically creates new sessions for each day:

**Day 1**:
```
review> stats
📅 Consecutive Days: 5 days
📝 Total Reviews Today: 8
```

**Day 2** (next day):
```
review> stats
📅 Consecutive Days: 6 days  ← Incremented!
📝 Total Reviews Today: 0    ← Reset for new day
```

## Tips and Best Practices

### 1. Review Consistently

```
# Check in daily, even if just for a few minutes
review> list
✨ All caught up! No notes due for review.

# Your streak continues even on light days!
review> stats
📅 Consecutive Days: 30 days 🔥
```

### 2. Be Honest with Ratings

Don't mark everything as "easy" just to clear the list quickly. Honest ratings lead to better long-term retention.

```
# Good practice:
review> mark complex-algorithm.md hard
# This ensures you'll see it again soon

# Avoid:
review> mark complex-algorithm.md easy
# This might schedule it too far in the future
```

### 3. Use the Help Command

```
review> help

Available Commands:
━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━

list, ls              Show all notes due for review
mark <file> <rating>  Mark a note as reviewed
                      Ratings: again, hard, good, easy
stats                 Display review statistics
scan                  Manually scan for new files
help, ?               Show this help message
exit, quit            Save and exit

Examples:
  list
  mark algorithms/sorting.md good
  stats
```

### 4. Organize Your Notes

Keep your notes in a logical directory structure:

```
notes/
├── algorithms/
│   ├── sorting.md
│   └── searching.md
├── languages/
│   ├── cpp/
│   │   ├── templates.md
│   │   └── smart-pointers.md
│   └── python/
│       └── decorators.md
└── math/
    ├── calculus.md
    └── linear-algebra.md
```

The system will discover all `.md` files recursively.

### 5. Review Statistics Regularly

```
review> stats

# Use this to:
# - Track your learning streak
# - Plan ahead for busy days
# - Celebrate your progress!
```

## Troubleshooting Common Issues

### Issue: "File not found" when marking

```
review> mark nonexistent.md good
❌ Error: File 'nonexistent.md' not found in review plan

# Solution: Use the exact path shown in 'list' command
review> list
# Copy the exact path from the output
```

### Issue: Too many notes due

```
review> list
127 notes due for review  😰

# Strategy 1: Focus on oldest/most important
review> mark oldest-note.md good
review> mark important-concept.md good

# Strategy 2: Use 'again' sparingly
# Only use 'again' when truly forgotten
# Use 'hard' for difficult but partially remembered content

# Strategy 3: Break into multiple sessions
# Review some now, some later today
```

### Issue: Streak broken after missing a day

```
review> stats
📅 Consecutive Days: 0 days  😢

# Don't worry! Just start again:
review> list
review> mark note.md good

# Tomorrow:
review> stats
📅 Consecutive Days: 1 day  🎉
```

### Issue: Notes not appearing in list

```
review> list
✨ All caught up! No notes due for review.

# But you know you have notes...

# Solution: Run scan
review> scan
🔍 Scanning for Markdown files...
✅ Found 42 notes
```

## Data Files

### Understanding the Data Files

The system creates three data files:

#### 1. review_plan.tsv
```tsv
path	created	last_review	due	difficulty	stability	reps	lapses
algorithms/sorting.md	1705305600	1705392000	1705478400	5.2	3.5	5	0
```

- **Location**: Current directory
- **Format**: Tab-separated values
- **Purpose**: Long-term review schedule
- **Editable**: Yes (carefully!)

#### 2. session_2024-01-15.json
```json
{
  "date": "2024-01-15",
  "reviewed_notes": ["algorithms/sorting.md"],
  "ratings": {"algorithms/sorting.md": "good"}
}
```

- **Location**: Current directory
- **Format**: JSON
- **Purpose**: Today's review progress
- **Editable**: Not recommended

#### 3. content_hashes.json
```json
{
  "file_hashes": {
    "algorithms/sorting.md": 12345678901234567890
  }
}
```

- **Location**: Current directory
- **Format**: JSON
- **Purpose**: Content change detection
- **Editable**: No

### Backing Up Your Data

```bash
# Backup all review data
cp review_plan.tsv review_plan.tsv.backup
cp content_hashes.json content_hashes.json.backup
cp session_*.json session_backup/

# Or use git
git add review_plan.tsv content_hashes.json session_*.json
git commit -m "Backup review data"
```

### Recovering from Data Loss

If you lose `review_plan.tsv`:
```
# System will recreate it on next run
./review_system

# All notes will be treated as new
# Review history will be lost
```

If you lose `session_*.json`:
```
# System will create new session for today
# Today's progress will be lost
# Long-term plan unaffected
```

If you lose `content_hashes.json`:
```
# System will recreate it
# All notes will be rehashed
# May trigger false "content changed" warnings
```

## Integration with Other Tools

### Using with Git

```bash
# Add review data to .gitignore if you don't want to track it
echo "session_*.json" >> .gitignore
echo "content_hashes.json" >> .gitignore

# Or track everything for backup
git add review_plan.tsv session_*.json content_hashes.json
git commit -m "Update review progress"
```

### Syncing Across Devices

```bash
# Device 1: Commit and push
git add review_plan.tsv
git commit -m "Review session"
git push

# Device 2: Pull and continue
git pull
./review_system
```

**Note**: Session files are date-specific, so syncing works well across devices used on different days.

## Conclusion

The Cross-Platform Markdown Note Review System helps you maintain consistent review habits with minimal friction. Start small, review regularly, and watch your knowledge retention improve!

For more information:
- [README.md](../README.md) - Project overview
- [ARCHITECTURE.md](ARCHITECTURE.md) - System design
- [BUILD.md](../BUILD.md) - Build instructions
- [CONTRIBUTING.md](../CONTRIBUTING.md) - Contributing guide
