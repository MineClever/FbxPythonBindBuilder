@echo off
chcp 65001 >nul
title FBX Python Bindings 配置工具

:: 切换到脚本所在目录
set "TOOL_DIR=%~dp0"
cd /d "%TOOL_DIR%"

:: 查找 Python
set "PYTHON="
for %%p in (python3 python py -3) do (
    where %%p >nul 2>&1 && set "PYTHON=%%p" && goto :found
)
:: 尝试公共安装路径
for %%v in (13 12 11 10 9 8) do (
    if exist "C:\Program Files\Python3%%v\python.exe" (
        set "PYTHON=C:\Program Files\Python3%%v\python.exe"
        goto :found
    )
)
echo [错误] 未找到 Python 解释器，请先安装 Python 3.8+
pause
exit /b 1

:found
echo 使用 Python: %PYTHON%
start "" "%PYTHON%" "%TOOL_DIR%tools\fbx_config.py"
exit /b 0
