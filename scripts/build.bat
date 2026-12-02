@echo off
SET binary_directory=bin
SET code_directory=code
SET include_directory=include
SET program_name=%1

if not exist %binary_directory% mkdir %binary_directory%

REM release build does not generate a .pdb, so delete it if it's in there, from a previous debug build, 
REM since it wouldn't match up with the binary
if exist %binary_directory%\%program_name%.pdb del /q %binary_directory%\%program_name%.pdb

REM compiler and flags. eliminates CRT dependency
SET cc=clang-cl
SET cflags=/nologo /W3 /WX /GS- /Gw
set libs=libvcruntime.lib kernel32.lib
set lflags=/fixed /incremental:no /opt:icf /opt:ref /SUBSYSTEM:CONSOLE

REM build tool code 
echo compiling %program_name%.c...
%cc% %cflags% /I%include_directory% %code_directory%/%program_name%.c -o %binary_directory%/%program_name%.exe %libs% /link %lflags%

