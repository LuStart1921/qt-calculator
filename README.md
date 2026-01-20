# Qt C++ Calculator

This is a simple calculator project built with Qt6 and CMake.

## Features
- Basic operations (addition, subtraction, multiplication, division)
- Clear functionality
- Backspace functionality

## Project Structure
- `src/`: Contains all source files.
  - `main.cpp`: The entry point of the application.
  - `mainwindow.h`: Header for the main window.
  - `mainwindow.cpp`: Implementation of the main window functionality.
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

Enjoy using your calculator!