@echo off
cd ..

cmake -B build -G "Ninja" -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
"C:\Program Files\Inno Setup 6\Compil32.exe" /cc "setup.iss"

pause