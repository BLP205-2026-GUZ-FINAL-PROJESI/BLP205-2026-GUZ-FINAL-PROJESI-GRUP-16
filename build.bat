@echo off
setlocal
g++ -std=c++11 -Wall -Wextra -pedantic main.cpp Modul2.cpp -o modul2.exe
if errorlevel 1 (
    echo.
    echo DERLEME BASARISIZ. Derleyici mesajini yukaridan kontrol edin.
    pause
    exit /b 1
)
echo.
echo DERLEME BASARILI.
echo Modul 2 baslatiliyor...
modul2.exe
pause
