@echo off
setlocal enabledelayedexpansion

set ROOT=%cd%
set SC=%ROOT%\bin\Debug\x64\shaderc.exe
set INCLUDE=%ROOT%\lib\bgfx\src\
set SHADERS=%ROOT%\neo\
set OUT=%ROOT%\bin\Debug\x64\
goto :gen

:compile
echo Compiling %2 for %1...

%SC% -f %SHADERS%\main.vs --bin2c main_vs_%1_%2 -o %ROOT%\neo\main.vs.h --type v --platform %1 -p %3 -i %INCLUDE%
%SC% -f %SHADERS%\main.fs --bin2c main_fs_%1_%2 -o %ROOT%\neo\main.fs.h --type f --platform %1 -p %3 -i %INCLUDE%

goto :eof

:gen
call :compile windows vulkan spirv10-10
::call :compile windows vulkan s_5_0

echo done.
