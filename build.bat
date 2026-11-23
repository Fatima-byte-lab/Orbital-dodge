@echo off
set SRCS=engine/src/avl_tree.cpp engine/src/avoidance.cpp engine/src/benchmark.cpp engine/src/decision_deadline.cpp engine/src/elementary_sorts.cpp engine/src/file_output.cpp engine/src/graph.cpp engine/src/logger.cpp engine/src/refine.cpp engine/src/rescreen.cpp engine/src/risk.cpp engine/src/safety_check.cpp engine/src/screener.cpp engine/src/settings.cpp engine/src/sgp4_wrapper.cpp engine/src/sorting.cpp engine/src/spatial_hash.cpp engine/src/tle_loader.cpp
echo Building the whole program...
g++ -std=c++11 -Wall -O2 -Iengine/include -Iengine/third_party/libsgp4 %SRCS% engine/src/main.cpp engine/libsgp4.a -o engine/orbital_dodge.exe
if errorlevel 1 exit /b 1
set CAT=%1
if "%CAT%"=="" set CAT=data\catalog_real.tle
engine\orbital_dodge.exe %CAT%