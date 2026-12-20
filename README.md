# c-program-haha

A tiny C console app that runs on Windows. A little menu of toys: temperature conversion,
dice, a guessing game, coin flip, unit conversion and a password generator.

## Build & run

### Option A: MSVC (Developer Command Prompt for VS)

    cl /W4 /Fe:app.exe main.c
    app.exe

### Option B: MinGW-w64 (gcc)

    gcc -Wall -Wextra -O2 main.c -o app.exe
    app.exe

## Requirements

- Windows 10/11
- Visual Studio Build Tools **or** MinGW-w64 (e.g. via MSYS2 or winlibs)

## What it does

Asks your name once, then loops on a menu:

| # | Feature | Notes |
|---|---------|-------|
| 1 | Celsius -> Fahrenheit | decimal input supported |
| 2 | Fahrenheit -> Celsius | decimal input supported |
| 3 | Dice roller | N dice, S sides (1-100 dice, 2-1000 sides) + total |
| 4 | Guess the number | 1-100, counts attempts, tracks best score this session |
| 5 | Coin flip | heads / tails |
| 6 | Unit converter | km<->miles, kg<->pounds, cm<->inches |
| 7 | Password generator | length 8-64, at least one lower/upper/digit/symbol |
| 8 | Exit | |

## Notes

- Pure C standard library only (`stdio`, `stdlib`, `string`, `ctype`, `time`) — no Windows-only headers.
- ASCII-only output so the classic Windows console never mangles it.
- Input is read line by line and validated; garbage input gets a friendly message instead of being
  treated as 0 (the old `atoi`/`atof` behaviour).
- The password generator uses `rand()`, so it is fine for fun, not for anything that matters.
  For real passwords use a proper generator with a CSPRNG.
