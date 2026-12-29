# NEXUS – Advanced Scientific Calculator

A modern desktop scientific calculator built with C++17 and Qt 6 Widgets.

## Features
- Arithmetic expressions, brackets and operator precedence
- Scientific functions: sin, cos, tan, asin, acos, atan, sqrt, ln, log and abs
- Constants pi and e; power, factorial and percentage
- Degree/radian mode
- Calculation history; click an item to reuse its expression
- Memory controls (MC, MR, M+, M-)
- Keyboard entry and a dark modern interface

## Requirements
- Qt 6 with the Widgets module
- CMake 3.16+
- A C++17 compiler

## Open in Qt Creator
1. Install Qt 6 and Qt Creator, including a desktop compiler kit.
2. Extract this repository.
3. Open `CMakeLists.txt` in Qt Creator.
4. Select a Desktop Qt 6 kit, configure, build and run.

## Build in a terminal
```bash
cmake -S . -B build
cmake --build build
```

## Example expressions
```text
(12 + 8) * 3
sqrt(144) + 5^2
sin(30) + cos(60)   # DEG mode
ln(e) + log(100)
5!
```

Educational project only; not intended for safety-critical calculations.

**Suggested GitHub commit:** `Initial commit: Build NEXUS scientific calculator`
