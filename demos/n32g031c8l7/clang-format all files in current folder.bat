@echo off
setlocal

rem set src directory path
set "ROOT_DIR=./"

rem 遍历根目录及其子目录中的所有 .c 和 .h 文件
for /r "%ROOT_DIR%" %%f in (*.c *.h) do (
    echo Formatting %%f
    clang-format -i "%%f"
)

echo All files formatted.
pause
endlocal
