# P9 - Smart Meter Billing and Alert System

Command-line C program. It reads hourly smart meter data (CSV), calculates power, energy,
time-of-use cost, power factor penalty and alerts, and writes a text report.

## Build
With make (Windows MSYS2: `mingw32-make`):

    make

Without make:

    gcc -std=c11 -Wall -Wextra -o smart_meter main.c input.c analysis.c control.c report.c

## Run
Linux / MSYS2 terminal:

    ./smart_meter sample_input.csv output.txt

Windows PowerShell:

    .\smart_meter sample_input.csv output.txt

## Behaviour
- Valid input: report written to the output file, exit code 0.
- Invalid record: `ERROR: invalid record at line N` on stderr, exit code 1, no report is written.
- Input file cannot be opened / wrong arguments: error message on stderr, exit code 1.

## Files
- common.h: shared constants, enums, struct (whole team)
- input.c/.h: Module 1, read and validate CSV
- analysis.c/.h: Module 2, power, energy, price period
- control.c/.h: Module 3, cost, penalty, alert
- report.c/.h: Module 4, report and SUMMARY
- main.c, Makefile
- sample_input.csv (original, not edited)
- tests/ and TESTS.md: test files, purpose and expected results
