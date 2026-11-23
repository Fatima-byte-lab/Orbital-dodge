@echo off
set NAME=%1
set NAME=%NAME:test_=%
set SRCS=engine/src/avl_tree.cpp engine/src/avoidance.cpp engine/src/benchmark.cpp engine/src/decision_deadline.cpp engine/src/elementary_sorts.cpp engine/src/file_output.cpp engine/src/graph.cpp engine/src/logger.cpp engine/src/refine.cpp engine/src/rescreen.cpp engine/src/risk.cpp engine/src/safety_check.cpp engine/src/screener.cpp engine/src/settings.cpp engine/src/sgp4_wrapper.cpp engine/src/sorting.cpp engine/src/spatial_hash.cpp engine/src/tle_loader.cpp
echo Compiling test_%NAME%.cpp with the engine files (this takes a little while)...
g++ -std=c++11 -Wall -g -Iengine/include -Iengine/third_party/libsgp4 engine/tests/test_%NAME%.cpp %SRCS% engine/libsgp4.a -o engine/test_%NAME%.exe
if errorlevel 1 exit /b 1
engine\test_%NAME%.exe
