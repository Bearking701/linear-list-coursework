Windows build and verification
==============================
1. Extract all files into one folder.
2. Open Developer Command Prompt for VS 2019 16.8+ / VS 2022, or a Windows
   terminal with MinGW-w64 GCC on PATH. Build as C, not C++.
3. Run: build_windows.cmd
   This builds the console program and runs the deterministic edge checks.
   If Python 3 is on PATH, it also checks all seven menu items on 100 seeds.
4. Run: linear_list.exe
   Enter 0 to show the fixed input, 1 through 7 for the tasks, 8 for random
   input, 9 to restore the sample, and 10 to exit.

MSVC manual build: cl /nologo /TC /std:c11 /W4 /WX /utf-8 linear_list.c
MinGW-w64: gcc -std=c11 -Wall -Wextra -Wpedantic -Werror linear_list.c -o linear_list.exe

Verify fixed case: common hex B and 10; distinct count 2; after removal
A and L1 each have 12 17 19. Windows and Linux may produce different random
sequences for the same seed; tests derive their expectations from the
inputs printed by the program.

This source package does not include a prebuilt executable.
