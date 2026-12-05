@echo off
g++ src/main.cpp -o main.exe -O3 -I include -L lib -DSFML_STATIC -lsfml-graphics-s -lsfml-window-s -lsfml-system-s -lopengl32 -lwinmm -lgdi32
if %errorlevel% equ 0 (
    echo [SUKSES] Kompilasi selesai! Menjalankan game...
    main.exe
) else (
    echo [ERROR] Terjadi kegagalan saat proses kompilasi.
    pause
)
