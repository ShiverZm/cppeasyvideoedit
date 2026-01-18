 @echo off

set BUILD_PATH=.\build

if exist BUILD_PATH (
	echo Remove dir: %BUILD_PATH%
	del /F /S /Q %BUILD_PATH% >&1 >NUL
)

mkdir %BUILD_PATH%

cd %BUILD_PATH%

cmake .. 

pause