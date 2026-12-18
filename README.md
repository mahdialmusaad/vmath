## Overview
Mathematical functions made for graphical software development.
## Features
- Type-generic mathematical macros
- Linear algebraic structures and operations (vectors, quaternions and matrices)
- Pseudo and cryptographic random number generation
- Perlin noise functions

This library makes use of certain extensions. It has been tested to work on GCC, Clang and MSVC, both in C and C++.
## Usage
This is a header-only library. Define `GMATH_IMPLEMENTATION` before including `gmath.h` in one file.

To make all functions static (e.g. using the library in only one file), define `GMATH_STATIC` as well.
