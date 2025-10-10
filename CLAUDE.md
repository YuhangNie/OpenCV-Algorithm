# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project Overview

This is an OpenCV-based computer vision and image processing learning project containing 20+ independent exercises that implement various image manipulation algorithms. Each exercise is a standalone C++ program that performs specific image processing tasks, covering topics from basic operations to advanced filtering and transformations.

## Build Commands

```bash
# Create and enter build directory
mkdir -p build && cd build

# Configure the project
cmake ..

# Build all executables
make

# Build a specific executable (e.g., q5)
make q5
```

The compiled executables are placed in the `bin/` directory at the project root.

## Running Programs

```bash
# Run from project root (examples)
./bin/q1      # Basic image operations
./bin/q5      # HSV color space conversion
./bin/q9      # Gaussian convolution
./bin/q10     # Noise reduction filters
./bin/q21     # Histogram equalization
./bin/q23     # Advanced histogram processing

# Or run from anywhere with full path
/Users/dawn/CS/Code/Project-opencv/bin/q9
```

Input images are located in `data/` and processed outputs are written back to the same directory.

## Code Architecture

**Independent Exercise Structure**: Each `qX.cpp` file is a self-contained program with its own `main()` function. There are no shared libraries or modules between exercises.

**Exercise Categories**:
- **Basic Operations** (q1-q4): Image loading, display, basic transformations
- **Color Space** (q5-q8): BGR↔HSV conversions, color manipulation
- **Filtering** (q9-q10): Gaussian blur, noise reduction
- **Advanced Processing** (q11-q26): Histogram operations, morphology, edge detection

**Custom Implementations**: Many files implement algorithms manually (e.g., BGR↔HSV conversions, convolution operations) rather than using OpenCV's built-in functions. This is intentional for learning purposes.

**Image Processing Pattern**: Most programs follow this structure:
1. Load image from `data/` using `imread()`
2. Apply pixel-level transformations via nested loops
3. Save result to `data/` using `imwrite()`

## Project Files

```
Project-opencv/
├── CMakeLists.txt       # CMake configuration (C++20, OpenCV)
├── src/                 # Source code directory
│   ├── q1-q26.cpp      # Main exercise files
│   ├── getImage.cpp    # Image utility
│   ├── getNoisyImage.cpp # Noise generation utility
│   └── test.cpp        # Testing utilities
├── bin/                 # Compiled executables (generated)
├── build/              # CMake build directory (generated)
└── data/               # Input/output images
    ├── input_*.png     # Various test images
    ├── *.jpg/png       # Input images
    └── *_output.*      # Generated outputs
```

## Known Issues & Fixes

**Path Inconsistency**: Some files use absolute paths (e.g., `q1.cpp`) while others use relative paths (e.g., `q5.cpp` with `../data/`). When adding new programs or modifying paths, be aware of which style is being used.

**q9.cpp - Gaussian Convolution (FIXED)**:
- ✅ Fixed循环变量混淆：卷积核索引从 `(i-K+n, j-K+m)` 修正为 `(i-K+m, j-K+n)`
- ✅ Fixed缺失高斯核权重：在周期边界填充实现中添加了 `GaussianKernel[m][n]` 乘法
- ✅ Circular padding 现已正确实现，使用 `((val % size + size) % size)` 处理负数取模
