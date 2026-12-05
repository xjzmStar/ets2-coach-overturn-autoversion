@echo off
rem 本地编译 (需 MinGW-w64 / 红熊猫 g++, C++11)
if not exist bin mkdir bin
g++ -shared -static-libgcc -static-libstdc++ -O2 -std=c++11 -fexec-charset=GBK -o bin\ets2_coach_plugin.dll src\coach_plugin.cpp
g++ -static -O2 -std=c++11 -mwindows -fexec-charset=GBK -o bin\gui_base.exe src\installer_gui.cpp -lshell32 -lgdi32 -luser32 -lcomdlg32 -lole32
python -c "import struct;b=open(r'bin\gui_base.exe','rb').read();d=open(r'bin\ets2_coach_plugin.dll','rb').read();open(r'bin\ets2_coach_installer.exe','wb').write(b+d+b'COACHDL1'+struct.pack('<Q',len(d)))"
echo Done: bin\ets2_coach_installer.exe
pause
