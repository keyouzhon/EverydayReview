@echo off
REM 部署脚本 - 将编译好的程序复制到指定目录

echo ========================================
echo   Note Review System - 部署工具
echo ========================================
echo.

REM 检查是否已编译
if not exist "build\Release\review_system.exe" (
    echo [错误] 找不到 build\Release\review_system.exe
    echo 请先运行以下命令编译程序：
    echo   mkdir build
    echo   cd build
    echo   cmake .. -G "Visual Studio 16 2019" -A x64
    echo   cmake --build . --config Release
    echo.
    pause
    exit /b 1
)

REM 询问目标目录
set /p TARGET_DIR="请输入笔记目录路径（例如：D:\MyNotes）: "

if "%TARGET_DIR%"=="" (
    echo [错误] 未指定目标目录
    pause
    exit /b 1
)

REM 检查目标目录是否存在
if not exist "%TARGET_DIR%" (
    echo [警告] 目录不存在: %TARGET_DIR%
    set /p CREATE="是否创建该目录？(Y/N): "
    if /i "%CREATE%"=="Y" (
        mkdir "%TARGET_DIR%"
        echo [成功] 已创建目录: %TARGET_DIR%
    ) else (
        echo [取消] 部署已取消
        pause
        exit /b 1
    )
)

REM 复制程序
echo.
echo [复制] review_system.exe -^> %TARGET_DIR%
copy /Y "build\Release\review_system.exe" "%TARGET_DIR%\" >nul

if %ERRORLEVEL% EQU 0 (
    echo [成功] 程序已复制到: %TARGET_DIR%
    echo.
    echo 使用方法：
    echo   1. 打开命令提示符
    echo   2. cd %TARGET_DIR%
    echo   3. review_system.exe
    echo.
    echo 程序会自动扫描该目录及所有子目录下的 .md 文件
    echo 复习数据将保存在 %TARGET_DIR%\.review_data 目录中
) else (
    echo [错误] 复制失败
)

echo.
pause
