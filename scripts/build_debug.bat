@echo off
SET binary_directory=bin
SET code_directory=code
SET include_directory=include
SET program_name=%1

if not exist %binary_directory% mkdir %binary_directory%

REM compiler and flags. CRT linked, ASAN used, and debug info generated
SET cc=clang-cl
SET cflags=/DAOC_DEBUG_BUILD /fsanitize=address /W3 /WX /Zi /DEBUG
set libs=
set lflags=

REM build tool code 
echo compiling %program_name%.c...
%cc% %cflags% /I%include_directory% %code_directory%/%program_name%.c -o %binary_directory%/%program_name%.exe %libs% /link %lflags%
