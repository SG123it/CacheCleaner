#!/bin/bash

cd ..

mkdir  Output
cmake -B build -G "Ninja"  -DCMAKE_BUILD_TYPE=Release
cmake --build build  --parallel

cd dependencies/LINUX

tar -czvf ../../Output/LinuxArchive.tar.gz \
  -C . . \
  -C ../../build CacheCleaner


cd ..