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
start "" "%~dp0Universal.toe"
popd
