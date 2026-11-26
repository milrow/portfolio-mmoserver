@echo off
setlocal

pushd "%~dp0.."

set PYTHON_CMD=

where python >nul 2>nul
if %ERRORLEVEL%==0 set PYTHON_CMD=python

if not defined PYTHON_CMD (
    where py >nul 2>nul
    if %ERRORLEVEL%==0 set PYTHON_CMD=py
)

if not defined PYTHON_CMD (
    echo Python was not found. Install Python or add it to PATH.
    popd
    exit /b 1
)

%PYTHON_CMD% DataConverter\convert_game_data.py
set RESULT=%ERRORLEVEL%
popd

exit /b %RESULT%
