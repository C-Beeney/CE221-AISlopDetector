@ECHO OFF
SETLOCAL EnableExtensions EnableDelayedExpansion

PUSHD "%~dp0"

SET "CXX=g++"
SET "FLAGS=-D__STDC_WANT_SECURE_LIB__=1 -O3 -std=gnu++23 -DCOMPLY_WITH_ASSIGNMENT -IHEADER -ISOURCE"
SET "OUT=out.exe"
SET "RSP=%TEMP%\gcc-%RANDOM%-%RANDOM%.rsp"

REM Generate source list with GCC-compatible paths
(
    FOR /F "delims=" %%F IN ('DIR /S /B /A-D SOURCE\*.CXX') DO (
        SET "FILE=%%F"
        ECHO "!FILE:\=/!"
    )
) > "%RSP%"

REM Compile and link
%CXX% %FLAGS% -o "%OUT%" @"%RSP%"
SET "RESULT=%ERRORLEVEL%"

REM Clean up
DEL /F /Q "%RSP%"

REM Report build status
IF "%RESULT%"=="0" (
    ECHO Build successful: %OUT%
) ELSE (
    ECHO Build failed: error %RESULT%
)

POPD
ENDLOCAL & EXIT /B %RESULT%