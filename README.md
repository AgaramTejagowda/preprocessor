Updated preprocessor project
## Project Overview

This project is a modular C-based mini preprocessor implementation that demonstrates important preprocessing concepts using C programming and preprocessor directives.

The program accepts a C source file as input and performs three major processing stages:

1. Comment removal
2. Header file processing
3. Macro substitution

After processing, the program generates a `.i` output file containing the processed C source code.

## Objective

The main objective of this project is to understand the internal working of basic C preprocessing operations and implement them using modular C programming.

The project provides practical understanding of:

- C preprocessor directives
- File handling
- String processing
- Character-by-character processing
- Header file processing
- Macro substitution
- Modular programming
- Makefile-based compilation

## Project Workflow

```text
Input C File
     |
     v
Task 1: Remove Comments
     |
     v
Temporary Comment-Free File
     |
     v
Task 2: Process Header Files
     |
     v
Temporary Header-Processed File
     |
     v
Task 3: Macro Substitution
     |
     v
Final .i Output FiLE
