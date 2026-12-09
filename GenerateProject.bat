@echo off
call vendor\bin\premake\premake5.exe vs2026

IF %ERRORLEVEL% NEQ 0 (
	echo.
	PAUSE
)