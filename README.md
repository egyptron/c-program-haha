# c-program-haha

A tiny C console app that runs on Windows. Greets you, converts temperatures, and rolls dice.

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

1. Asks your name and greets you
2. Menu loop:
   - Celsius -> Fahrenheit
   - Fahrenheit -> Celsius
   - Roll a die
   - Exit

Pure C standard library only (`stdio`, `stdlib`, `string`, `time`) — no Windows-only headers, ASCII-only output so the Windows console never mangles it.
