@echo off
setlocal EnableDelayedExpansion
cd /d "%~dp0"

set "ERR=0"

set "NINJA_EXE="
if exist "%~dp0\tools\ninja.exe" set "NINJA_EXE=%~dp0\tools\ninja.exe"

if "%ANDROID_NDK%"=="" (
  if exist "%LOCALAPPDATA%\Android\Sdk\ndk-bundle" set "ANDROID_NDK=%LOCALAPPDATA%\Android\Sdk\ndk-bundle"
  for /d %%D in ("%LOCALAPPDATA%\Android\Sdk\ndk\*") do set "ANDROID_NDK=%%D"
)
if "%ANDROID_NDK%"=="" (
  echo ANDROID_NDK not set and no default NDK found.
  echo Please set ANDROID_NDK to your NDK root, e.g.:
  set "ERR=1"
  goto :END
)

set "BUILD_DIR=build"
set "DEPS_DAEMON=%~dp0..\HappyClient\deps\daemon"
if not exist "%DEPS_DAEMON%" mkdir "%DEPS_DAEMON%"
set "LLVM_STRIP_EXE=%ANDROID_NDK%\toolchains\llvm\prebuilt\windows-x86_64\bin\llvm-strip.exe"

if not "%1"=="" (
  set "ABI_LIST=%1"
) else (
  set "ABI_LIST=arm64-v8a armeabi-v7a"
)

if "%NINJA_EXE%"=="" (
  echo Ninja not found. Put ninja.exe in HappyAndroidDaemon\tools\
  echo Download: https://github.com/ninja-build/ninja/releases
  set "ERR=1"
  goto :END
)

for %%A in (%ABI_LIST%) do (
  call :BUILD_ONE %%A
  if errorlevel 1 (
    set "ERR=1"
    goto :END
  )
)

echo.
echo Done. Built ABIs: %ABI_LIST%
goto :END

:BUILD_ONE
set "ABI=%~1"
set "ABI_BUILD_DIR=%BUILD_DIR%\%ABI%"
set "OUT=out\%ABI%\perfdeck_daemon"
set "DEPS_ABI_DIR=%DEPS_DAEMON%\%ABI%"
set "ANDROID_PLATFORM_ARG=android-21"

echo.
echo Building for Android %ABI% with NDK: %ANDROID_NDK%
cmake -B "%ABI_BUILD_DIR%" -G Ninja -S . ^
  -DANDROID_ABI=%ABI% ^
  -DANDROID_PLATFORM=%ANDROID_PLATFORM_ARG% ^
  -DCMAKE_BUILD_TYPE=MinSizeRel ^
  -DCMAKE_TOOLCHAIN_FILE="%ANDROID_NDK%\build\cmake\android.toolchain.cmake" ^
  -DCMAKE_MAKE_PROGRAM="%NINJA_EXE%"
if errorlevel 1 exit /b 1

cmake --build "%ABI_BUILD_DIR%"
if errorlevel 1 exit /b 1

if exist "%LLVM_STRIP_EXE%" (
  "%LLVM_STRIP_EXE%" --strip-all "%OUT%"
  if errorlevel 1 exit /b 1
)

if not exist "%DEPS_ABI_DIR%" mkdir "%DEPS_ABI_DIR%"
copy /Y "%OUT%" "%DEPS_ABI_DIR%\perfdeck_daemon" >nul
echo Copied to %DEPS_ABI_DIR%\perfdeck_daemon
echo Executable: %OUT%
exit /b 0

:END
if not "%ERR%"=="0" (
  echo.
  echo Build failed.
)
echo.
pause
endlocal & exit /b %ERR%
