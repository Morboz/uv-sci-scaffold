# Makefile for sci-lib-demo development tasks

.PHONY: help build install test lint format clean format-cpp lint-cpp all pre-commit install-hooks

# Default target
help:
	@echo "Available commands:"
	@echo "  build         - Build the package"
	@echo "  install       - Install the package in development mode"
	@echo "  test          - Run tests"
	@echo "  lint          - Run Python linting with ruff"
	@echo "  format        - Format Python code with ruff"
	@echo "  format-cpp    - Format C++ code with clang-format"
	@echo "  lint-cpp      - Run C++ linting with clang-tidy"
	@echo "  pre-commit    - Run all pre-commit hooks on all files"
	@echo "  install-hooks - Install pre-commit git hooks"
	@echo "  all           - Run format, lint, and test"
	@echo "  clean         - Clean build artifacts"

# Build the package
build:
	uv build

# Install in development mode
install:
	uv pip install -e .

# Run tests
test:
	uv run pytest tests/ -v

# Run Python linting
lint:
	uv run ruff check src/python/ tests/

# Format Python code
format:
	uv run ruff format src/python/ tests/

# Format C++ code
format-cpp:
	@find src/cpp include -name "*.cpp" -o -name "*.hpp" | xargs clang-format -i

# Run C++ linting
lint-cpp:
	@find src/cpp include -name "*.cpp" -o -name "*.hpp" | xargs clang-tidy

# Run all checks (includes pre-commit hooks)
all: pre-commit test

# Install pre-commit git hooks
install-hooks:
	uv run pre-commit install
	uv run pre-commit install --hook-type commit-msg

# Run pre-commit hooks on all files
pre-commit:
	uv run pre-commit run --all-files

# Clean build artifacts
clean:
	rm -rf build/ dist/ *.egg-info/
	rm -rf .pytest_cache/
	find . -type d -name __pycache__ -exec rm -rf {} + 2>/dev/null || true
	find . -type f -name "*.pyc" -delete
