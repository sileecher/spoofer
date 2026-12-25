@echo off
setlocal
pushd "%~dp0" || exit /b 1
set "kit=D:\DevTools\Cpp"
set "PATH=%kit%\Qt\6.12.1\mingw_64\bin;%kit%\Qt\Tools\mingw1510_64\bin;%kit%\CMake\bin;%kit%\Ninja;%PATH%"
cmake.exe --preset release || goto failed
cmake.exe --build --preset release || goto failed
ctest.exe --preset release || goto failed
cmake.exe --install build\qt-release --prefix . || goto failed
echo Hazir: %CD%\bin\HardwareInfo.exe
popd
exit /b 0

:failed
echo Derleme tamamlanamadi. Yukaridaki hata iletisini kontrol edin.
popd
if /i not "%~1"=="--no-pause" pause
exit /b 1
