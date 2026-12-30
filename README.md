# Qt C++ Calculator

This is a simple calculator project built with Qt6 and CMake.

## Features
- Immediate execution (`2 + 3 × 4 = 20`), pending operation display and repeated equals.
- `±` changes sign. `CE` clears the current entry; `C` resets everything.
- Percentages are relative for addition/subtraction (`200 + 10% = 220`)
  and fractional for multiplication/division (`200 × 10% = 20`).
- Keyboard and keypad: digits, decimal point, `+ - * / %`, Enter or `=`,
  Backspace, Delete (`CE`) and Escape (`C`).
- Enter a digit to restart after division by zero. Use `C` or `CE` after
  an out-of-range error (including entries longer than 32 characters).

## Project Structure
- `src/`: Contains all source files.
  - `main.cpp`: The entry point of the application.
  - `mainwindow.h`: Header for the main window.
  - `calculator.cpp`: Qt-independent calculation and input state.
  - `mainwindow.cpp`: Button and keyboard handling.
  - `mainwindow.ui`: UI design for the main window.

- `CMakeLists.txt`: CMake configuration file for building the project.

### Building with Qt6 + CMake
1. Make sure you have [Qt6](https://www.qt.io/download) and CMake installed.
2. Clone the repository:
   ```bash
   git clone https://github.com/LuStart1921/qt-calculator.git
   cd qt-calculator
   ```
3. Create a build directory:
   ```bash
   mkdir build
   cd build
   ```
4. Run CMake:
   ```bash
   cmake ..
   ```
5. Build the project:
   ```bash
   cmake --build .
   ```
6. Run the application.

### Tests

The default build requires Qt6 Test. Run `ctest --output-on-failure` from
the build directory to check the calculation engine and offscreen Qt window
against the same key sequences. Use `-DBUILD_TESTING=OFF` for an app-only build.

To run just the engine tests without Qt, from the repository root:

```sh
g++ -std=c++17 -Isrc src/calculator.cpp tests/calculator_test.cpp -o calculator_test
./calculator_test
```