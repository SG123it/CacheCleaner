@echo off
cd ..

cmake -B build -G "Ninja"
cmake --build build
"C:\Program Files\Inno Setup 6\Compil32.exe" /cc "setup.iss"

pause