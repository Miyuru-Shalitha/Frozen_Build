@echo off

if not exist build mkdir build

pushd build
cl /Zi /nologo ..\source\main.c /Fe:Frozen_Build.exe user32.lib kernel32.lib
popd
