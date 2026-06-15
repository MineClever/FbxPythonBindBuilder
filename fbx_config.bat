@echo off
chcp 65001 >nul
title FBX Python Bindings 配置工具

:: 切换到工具目录
cd /d "%~dp0"

:: 使用环境中的默认 Python
python -c "from PySide6.QtWidgets import QApplication" 2>nul
if %ERRORLEVEL% NEQ 0 (
    echo 正在安装 PySide6…
    python -m pip install PySide6 -q
)

echo 启动配置工具…
start "" python "%~dp0tools\fbx_config.py"
exit /b 0
