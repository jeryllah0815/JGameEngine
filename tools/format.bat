@echo off
setlocal

cd /d "%~dp0.."

where clang-format >nul 2>&1

if errorlevel 1 (
    echo clang-format is not installed.
    exit /b 1
)

echo Formatting JGameEngine...

echo Formatting Core...
for /r "core\src" %%F in (*.h *.hpp *.cpp) do (
    clang-format -i --style=file "%%F"
    if errorlevel 1 exit /b 1
)

echo Formatting Editor...
for /r "editor\src" %%F in (*.h *.hpp *.cpp) do (
    clang-format -i --style=file "%%F"
    if errorlevel 1 exit /b 1
)

echo Formatting complete.

endlocal