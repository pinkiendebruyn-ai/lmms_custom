@echo off
REM Fast incremental build script for LMMS (low-CPU friendly)
REM Usage: build-fast.bat [target]
REM   No args    = compile core object files only (fastest, no link)
REM   lmms       = compile + link the executable
REM   <plugin>   = compile + link a specific plugin DLL

set BUILD_DIR=build-fast
set JOBS=2
set NINJA_DIR=C:\Program Files\Microsoft Visual Studio\18\Insiders\Common7\IDE\CommonExtensions\Microsoft\CMake\Ninja
set PATH=%NINJA_DIR%;%PATH%

if not exist %BUILD_DIR% (
    echo Configuring build...
    cmake -S . -B %BUILD_DIR% -G Ninja ^
        -DCMAKE_BUILD_TYPE=Release ^
        -DWANT_QT6=ON ^
        -DQt6_DIR=C:/Qt/6.8.3/msvc2022_64/lib/cmake/Qt6 ^
        -DCMAKE_TOOLCHAIN_FILE=C:/vcpkg/scripts/buildsystems/vcpkg.cmake ^
        -DWITH_ZYN=OFF -DWITH_CARLA=OFF -DWITH_JACK=OFF ^
        -DWITH_ALSA=OFF -DWITH_PULSEAUDIO=OFF -DWITH_SDL=OFF ^
        -DWITH_PORTAUDIO=OFF -DWITH_SNDIO=OFF -DWITH_SAMPLERATE=OFF ^
        -DWITH_LV2=OFF -DWITH_VST=OFF -DLMMS_MINIMAL=ON ^
        -DUSE_COMPILE_CACHE=ON
    if errorlevel 1 (
        echo CMake configure failed!
        exit /b 1
    )
)

if "%1"=="" (
    echo === Compiling core object files only (no link) ===
    cmake --build %BUILD_DIR% --target lmmsobjs -j %JOBS%
) else (
    echo === Building target: %1 ===
    cmake --build %BUILD_DIR% --target %1 -j %JOBS%
)

if errorlevel 1 (
    echo Build failed!
    exit /b 1
) else (
    echo Build succeeded!
)
