#!/bin/bash

# 部署脚本 - 将编译好的程序复制到指定目录

echo "========================================"
echo "  Note Review System - 部署工具"
echo "========================================"
echo

# 检查是否已编译
if [ ! -f "build/review_system" ]; then
    echo "[错误] 找不到 build/review_system"
    echo "请先运行以下命令编译程序："
    echo "  mkdir build && cd build"
    echo "  cmake .. -DCMAKE_BUILD_TYPE=Release"
    echo "  cmake --build . -j\$(nproc)"
    echo
    exit 1
fi

# 询问目标目录
read -p "请输入笔记目录路径（例如：~/Documents/notes）: " TARGET_DIR

# 展开波浪号
TARGET_DIR="${TARGET_DIR/#\~/$HOME}"

if [ -z "$TARGET_DIR" ]; then
    echo "[错误] 未指定目标目录"
    exit 1
fi

# 检查目标目录是否存在
if [ ! -d "$TARGET_DIR" ]; then
    echo "[警告] 目录不存在: $TARGET_DIR"
    read -p "是否创建该目录？(y/n): " CREATE
    if [ "$CREATE" = "y" ] || [ "$CREATE" = "Y" ]; then
        mkdir -p "$TARGET_DIR"
        echo "[成功] 已创建目录: $TARGET_DIR"
    else
        echo "[取消] 部署已取消"
        exit 1
    fi
fi

# 复制程序
echo
echo "[复制] review_system -> $TARGET_DIR"
cp "build/review_system" "$TARGET_DIR/"

if [ $? -eq 0 ]; then
    chmod +x "$TARGET_DIR/review_system"
    echo "[成功] 程序已复制到: $TARGET_DIR"
    echo
    echo "使用方法："
    echo "  1. cd $TARGET_DIR"
    echo "  2. ./review_system"
    echo
    echo "程序会自动扫描该目录及所有子目录下的 .md 文件"
    echo "复习数据将保存在 $TARGET_DIR/.review_data 目录中"
else
    echo "[错误] 复制失败"
    exit 1
fi

echo
