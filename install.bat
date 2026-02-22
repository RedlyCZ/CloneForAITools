@echo off
SETLOCAL

:: 1. Make sure build directory exists
SET "BUILD_DIR=%~dp0\build"
if not exist "%BUILD_DIR%" (
	mkdir "%BUILD_DIR%"
) 

:: 2. Configure project
echo --- Configuring project ---
echo.
cmake --preset x64-debug
IF %ERRORLEVEL% NEQ 0 (
	echo Configuration failed
	goto :END
)
echo.

:: 2. Build project
echo --- Building project ---
echo.
cmake --build --preset x64-debug
IF %ERRORLEVEL% NEQ 0 (
	echo Build failed
	goto :END
)
echo.

echo Installation successfull

:END
pause 
ENDLOCAL