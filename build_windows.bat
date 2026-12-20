@echo off
echo ===================================================
echo   FL Drum Rack Studio - Сборка VST3 для FL Studio
echo ===================================================
where cmake >nul 2>nul
if errorlevel 1 (
    echo [ОШИБКА] CMake не найден. Установите CMake и Visual Studio 2022 Build Tools (C++).
    pause
    exit /b 1
)
cmake -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release --target FLDrumRackStudio_VST3
echo.
echo Готово! Ваш плагин находится здесь:
echo build\FLDrumRackStudio_artefacts\Release\VST3\FL Drum Rack Studio.vst3
echo.
echo Скопируйте эту папку в:
echo C:\Program Files\Common Files\VST3\
echo Затем в FL Studio: Options -> Manage plugins -> Find installed plugins.
pause
