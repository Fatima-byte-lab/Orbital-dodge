@echo off
setlocal enabledelayedexpansion
cd /d "%~dp0"
set NAME=%1
set NAME=%NAME:test_=%
set SRC=
if exist engine\src%NAME%.cpp set SRC=engine/src/%NAME%.cpp
if exist engine\tests%NAME%.deps (
for /f "usebackq delims=" %%f in ("engine\tests%NAME%.deps") do set SRC=!SRC! engine/src/%%f
)
g++ -std=c++11 -Wall -g -Iengine/include engine/tests/test_%NAME%.cpp !SRC! -o engine/test_%NAME%.exe
if errorlevel 1 exit /b 1
engine\test_%NAME%.exe