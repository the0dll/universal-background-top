@echo off
setlocal
pushd "%~dp0" || exit /b 1
"Setup\python\python.exe" -I -B "Setup\bootstrap.py"
if errorlevel 1 (
  echo Setup failed. Check the connection and write access, then run run.cmd again.
  popd
  pause
  exit /b 1
)
for /f "delims=" %%D in ('dir /ad /b /o-n "%ProgramFiles%\Derivative\TouchDesigner.20??.?????" 2^>nul') do (
  if exist "%ProgramFiles%\Derivative\%%D\bin\TouchDesigner.exe" (
    start "" "%ProgramFiles%\Derivative\%%D\bin\TouchDesigner.exe" "%~dp0Universal.toe"
    goto done
  )
)
start "" "%~dp0Universal.toe"
:done
popd
