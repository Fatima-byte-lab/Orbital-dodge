@echo off
if not exist engine\third_party\libsgp4 (
  echo ERROR: run this from the main Orbital-dodge folder
  exit /b 1
)
if not exist engine\obj mkdir engine\obj
echo Building the SGP4 library (only needed once, about a minute)...
for %%f in (engine\third_party\libsgp4\*.cc) do g++ -std=c++11 -O2 -c %%f -o engine/obj/%%~nf.o
if exist engine\libsgp4.a del engine\libsgp4.a
for %%f in (engine\obj\*.o) do ar rcs engine/libsgp4.a %%f
if not exist engine\libsgp4.a (
  echo ERROR: libsgp4.a was not made
  exit /b 1
)
echo libsgp4.a is ready.
