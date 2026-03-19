# Sudoku-Validator
# C++ Sudoku Validator

## Overview
This is a C++ program that reads Sudoku puzzles from a text file and validates them based on standard Sudoku rules. 
It checks for duplicate digits across all 9 rows, 9 columns, and all 9 of the 3x3 sectors. It also identifies whether a puzzle is "solved" (full and valid) 
or just "valid" (contains empty spaces but no rule violations).

## Technical Highlights
This project was built to demonstrate advanced memory management and pointer manipulation in C++:
* **Dynamic Memory Allocation:** Uses `new` and `delete[]` to manage a 1D heap-allocated array, ensuring no memory leaks.
* **1D to 2D Array Mapping:** Navigates a flat 81-character 1D array as if it were a 9x9 2D grid using mathematical jump offsets.
* **Strict Pointer Arithmetic:** Traverses and validates the grid using pure pointer arithmetic (`ptr++`, `ptr += 9`) without relying on array bracket notation `[]` or standard pointer offsets `*(ptr + i)`.
* **Robust File I/O:** Safely handles file reading, newline character skipping, and EOF triggers for multiple consecutive puzzles.

## Files Included
* `main.cpp`: Contains the core logic, memory allocation, and validation functions.
* `test_puzzles.txt`: A sample text file containing various Sudoku puzzles (solved, incomplete, and purposefully invalid) for testing.

## How to Run
1. Ensure you have a C++ compiler (like GCC or Clang) installed.
2. Clone this repository to your local machine.
3. Compile the code using the terminal: 
   `g++ main.cpp -o sudoku_validator`
4. Run the executable: 
   `./sudoku_validator`
5. When prompted, enter the name of your text file (e.g., `test_puzzles.txt`).

