@echo off
setlocal
pushd "%~dp0"
where cl >nul 2>&1
if not errorlevel 1 goto msvc
where gcc >nul 2>&1
if not errorlevel 1 goto gcc
echo No compiler found. Open a Visual Studio Developer Command Prompt or add MinGW-w64 gcc to PATH.
set "rc=1"
goto done
:msvc
cl /nologo /TC /std:c11 /W4 /WX /utf-8 linear_list.c /Fe:linear_list.exe
if errorlevel 1 goto fail
cl /nologo /TC /std:c11 /W4 /WX /utf-8 verify_edges.c /Fe:verify_edges.exe
if errorlevel 1 goto fail
goto tests
:gcc
gcc -std=c11 -Wall -Wextra -Wpedantic -Werror linear_list.c -o linear_list.exe
if errorlevel 1 goto fail
gcc -std=c11 -Wall -Wextra -Wpedantic -Werror verify_edges.c -o verify_edges.exe
if errorlevel 1 goto fail
:tests
verify_edges.exe
if errorlevel 1 goto fail
where py >nul 2>&1
if errorlevel 1 goto python
py -3 verify_menu.py
if errorlevel 1 goto fail
goto success
:python
where python >nul 2>&1
if errorlevel 1 goto nopy
python verify_menu.py
if errorlevel 1 goto fail
goto success
:nopy
echo Python 3 not found. Built both executables and passed edge checks. 100-seed menu verification NOT RUN.
set "rc=2"
goto done
:success
echo Build and both Windows checks passed. Run linear_list.exe to open the menu.
set "rc=0"
goto done
:fail
set "rc=1"
:done
popd
exit /b %rc%
