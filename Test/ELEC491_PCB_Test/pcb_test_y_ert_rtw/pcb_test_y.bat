@set PATH=C:\Program Files\MATLAB\R2026b/bin/win64;%PATH%
@where /q "gmake"
@if %ERRORLEVEL% NEQ 0 (
    @echo Unable to find command "gmake", which is required to build code. 1>&2
    @exit /B 1
)
"gmake"  -j7  SHELL="%SystemRoot%/system32/cmd.exe" -f pcb_test_y.mk all
@if %ERRORLEVEL% NEQ 0 (
    @echo The gmake command returned an error of %errorlevel% 1>&2
    @exit /B 1
)

