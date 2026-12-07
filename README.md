# Square Image Module & Pixel Probability Estimation (C)

Lab (TP2) from the C programming course at **INSA Rennes** (EII department).
It implements a small image module in C: a square grayscale image held in
dynamically allocated memory, loaded from a raw binary file, and analysed to
estimate how often each pixel value appears.

This is the first building block of a **Huffman coding** pipeline: the
per-value probabilities computed here are what a Huffman encoder needs to build
its code tree.

## What it does

- **Allocates a square image** (`ImageSquare`) as an array of row pointers,
  each row being its own `uint16_t` array, all initialised to 0.
- **Reads and writes pixels** through simple accessors (`getPixel`, `setPixel`).
- **Fills an image with random 0/1 values** and prints it as a matrix.
- **Loads an image from a raw binary file** (`.IM`): pixels are stored as
  consecutive 16-bit values, row after row. The side length is deduced from the
  file size (number of pixels must be a perfect square).
- **Estimates pixel-value probabilities**: counts how many times each value
  in `[0, NBVALUES-1]` (here 0–7) appears, then divides by the total number of
  pixels.
- **Frees everything** cleanly (each row, then the row table, then the struct).

## Project structure

| File | Role |
|---|---|
| `image.h` / `image.c` | `ImageSquare` struct: creation, pixel access, random fill, display, loading from file, freeing |
| `image-proba.h` / `image-proba.c` | `readProbaFromFile`: histogram of pixel values, normalised to probabilities |
| `test.h` / `test.c` | Tiny unit-test helpers that print **PASSED** (green) or **FAILED** (red) |
| `main.c` | Test program exercising every function on a 4×4 image and the two sample images |
| `IM1.IM`, `IM2.IM` | Sample 64×64 images (8192 bytes = 4096 pixels × 2 bytes), values 0–7 |
| `Makefile`, `CMakeLists.txt` | Two ways to build |
| `Doxyfile` | Doxygen configuration for generating the documentation |

## Memory layout

```
ImageSquare
├── side_size = N
└── rows ──► [ ptr0 | ptr1 | ... | ptrN-1 ]
               │      │
               ▼      ▼
             [p p p ... p]   ← row 0 (N × uint16_t)
                    [p p p ... p]   ← row 1
```

Each row is a separate allocation, so `rows[i][j]` reads pixel (row i, column j).

## Build & run

With Make:

```bash
make
./main
make clean
```

With CMake:

```bash
mkdir build && cd build
cmake ..
make
./main
```

> **Note:** `main.c` currently opens `IM1.IM` and `IM2.IM` with absolute paths
> from my machine. To run it elsewhere, change them to `"IM1.IM"` / `"IM2.IM"`
> and run `./main` from the project folder.

## Expected output

The program prints the random 4×4 binary image, then one line per test, e.g.:

```
Test createImageSquare (getImageSideSize) : PASSED
Test setPixel : PASSED
Test loadImageSquare (getPixel) : PASSED
**** Probabilities: 0:0.094482  - 1:0.209717  - ... - 7:0.037598
Test readProbaFromFile : PASSED
```

For `IM1.IM`, for example, value 3 is the most frequent (1603 of 4096 pixels,
about 39 %).

## Documentation

```bash
doxygen Doxyfile
```

## Concepts practised

- Dynamic 2D allocation with `calloc` and matching `free`
- Opaque-style data structure with accessor functions
- Binary file I/O (`fopen`, `fseek`/`ftell`, `fread`)
- Input validation and error handling (bad file size, out-of-range values)
- Modular C (headers, include guards, separate compilation)
- Lightweight unit testing

## Author

Yannis Zongo, engineering student at INSA Rennes (EII).
Skeleton code and test files provided by the course teaching staff.
