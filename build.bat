@echo off

if not exist build (
    mkdir build
)

cd build

cmake ..
if errorlevel 1 goto :error

cmake --build .
if errorlevel 1 goto :error

Eco.exe

goto :eof

:error
echo.
echo Build failed.
pause
exit /b 1