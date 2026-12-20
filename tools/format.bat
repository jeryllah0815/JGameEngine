@echo off
setlocal

cd /d "%~dp0.."

where clang-format >nul 2>&1

if errorlevel 1 (
    echo clang-format is not installed.
    exit /b 1
)

echo Formatting JGameEngine...

for %%D in (core\src editor\src) do (
    for /r %%D %%F in (*.h *.hpp *.cpp) do (
        clang-format -i --style=file "%%F"
        if errorlevel 1 exit /b 1
    )
)

echo Formatting complete.
endlocal