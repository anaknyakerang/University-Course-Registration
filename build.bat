@echo off
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvarsall.bat" x64
cl main.cpp bst.cpp mahasiswa.cpp matkul.cpp /EHsc /Fe:registrasi.exe
