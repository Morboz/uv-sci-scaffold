# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project Overview

`sci-lib-demo` is a high-performance scientific computing library with C++ core and Python interface. It demonstrates modern Python packaging with uv, scikit-build-core, and performance-optimized C++ implementations.

## Development Commands

### Build and Install
- `make build` or `uv build` - Build the package using scikit-build-core
- `make install` or `uv pip install -e .` - Install in development mode
- `make clean` - Clean build artifacts

### Code Quality
- `make lint` - Run Python linting with ruff
- `make format` - Format Python code with ruff
- `make format-cpp` - Format C++ code with clang-format
- `make lint-cpp` - Run C++ static analysis with clang-tidy
- `make pre-commit` - Run all pre-commit hooks on all files
- `make install-hooks` - Install pre-commit git hooks (run once after setup)
- `make all` - Run all formatting, linting, and tests (includes pre-commit)

### Testing
- `make test` or `uv run pytest tests/ -v` - Run the full test suite
- `uv run pytest tests/test_math_functions.py::test_dot_product -v` - Run a specific test function
- `uv run pytest tests/ -k "math"` - Run tests matching a keyword pattern

## Architecture

### C++ Core (`src/cpp/`)
- **MathFunctions**: High-performance mathematical operations with SIMD optimizations
  - Vector operations (dot product, addition, scaling) using AVX2
  - Matrix multiplication with cache-friendly algorithms
  - Statistical functions (mean, variance, standard deviation)
  - Fast exponential and logarithm functions

- **DataProcessing**: Efficient data manipulation utilities
  - Filtering and transformation with function objects
  - Moving average and variance with O(n) sliding window
  - Min-max and z-score normalization
  - Linear interpolation and resampling

### Python Interface (`src/python/sci_lib_demo/`)
- Uses pybind11 for Python/C++ bindings
- Supports both Python lists and NumPy arrays through overloaded function bindings
- Organized into `math` and `data` submodules
- Automatic type conversion between Python and C++ types
- Zero-copy handling of NumPy arrays when possible for maximum performance

### Build System
- **scikit-build-core**: Modern Python build backend using CMake
- **CMake**: Handles C++ compilation, linking, and Python module creation
- **uv**: Python dependency management and virtual environment
- **pybind11**: Generates Python bindings from C++ code
- C++ code is compiled as a static library (`sci_lib_core`) and linked to the Python module

## Performance Features

- **SIMD Optimizations**: AVX2 instructions for vector operations on x86_64
- **Compiler Flags**: -O3 optimization with -march=native for CPU-specific tuning
- **Memory Efficiency**: Minimal allocations, in-place operations where possible
- **Type Safety**: Template-based implementations for compile-time optimization

## Code Quality Standards

### Pre-commit Hooks
This project uses pre-commit to automate code quality checks:
- **Automatic formatting**: Python (ruff), C++ (clang-format), CMake (cmake-format)
- **Linting**: Python (ruff, bandit), C++ (clang-tidy)
- **Type checking**: Python (mypy)
- **General checks**: Trailing whitespace, file endings, large files, merge conflicts

### Python
- **ruff**: Linting and formatting with Google-style line length (88 chars)
- **bandit**: Security vulnerability scanning
- **mypy**: Static type checking with strict mode
- **pytest**: Comprehensive test coverage including integration tests
- **Type hints**: Full type annotation support required

### C++
- **clang-format**: Google style with 4-space indentation (.clang-format config)
- **clang-tidy**: Modern C++ guidelines with bug-prone checks as errors (.clang-tidy config)
- **C++17**: Modern C++ features with std library algorithms
- **SIMD optimization**: AVX2 intrinsics for vector operations

## Testing Strategy

- **Unit Tests**: Individual function testing for both math and data modules
- **Integration Tests**: End-to-end workflow testing
- **Performance Tests**: Validation of C++ optimizations
- **Type Tests**: Both Python list and NumPy array interfaces
- Tests are located in `tests/` directory with clear naming conventions

## Development Notes

- All C++ exceptions are properly caught and converted to Python exceptions
- The build system automatically detects the Python version and builds appropriate wheels
- When modifying C++ code, remember to update both the header files in `include/` and implementation files in `src/cpp/`
- Python bindings are defined in `src/cpp/bindings.cpp` and support both std::vector and NumPy array interfaces
- Use `uv sync --group dev` to install development dependencies

### Pre-commit Setup
After cloning the repository:
1. Install dependencies: `uv sync --group dev`
2. Install git hooks: `make install-hooks`
3. Pre-commit hooks will now run automatically on each commit
4. Run `make pre-commit` to manually check all files
5. Run `make all` for a complete code quality check and test suite
