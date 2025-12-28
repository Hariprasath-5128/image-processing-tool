@echo off
echo Starting compilation of all image filters...

REM Move to filters directory relative to build folder
cd /d "%~dp0..\src\filters"

REM Loop through each filter directory
for /d %%D in (*) do (
    echo Compiling %%D
    cd %%D

    REM Compile all C files in the folder
    gcc *.c -o %%D

    cd ..
)

echo All filters compiled successfully.
pause


REM   Open Command Prompt
REM   Go to:  Project_C\build
REM   Run:    compile_all.bat

