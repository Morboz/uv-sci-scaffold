"""
sci-lib-demo: A high-performance scientific computing library with C++ core and Python interface.

This library provides optimized mathematical operations and data processing functions
implemented in C++ for performance-critical sections, with a user-friendly Python interface.
"""

__version__ = "0.1.0"
__author__ = "Sci Lib Demo Team"

try:
    from . import sci_lib_demo  # type: ignore
except ImportError:
    import warnings

    warnings.warn(
        "Failed to import compiled C++ extension. "
        "Make sure the package has been properly built with scikit-build-core.",
        ImportWarning,
        stacklevel=2,
    )
    raise

# Import high-performance functions from C++ module
math = sci_lib_demo.math
data = sci_lib_demo.data

# Re-export main functions for easier access
__all__ = [
    "math",
    "data",
    "version",
]


def version() -> str:
    """Return the version of the library."""
    return __version__
