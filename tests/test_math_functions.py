"""Test mathematical functions."""

import numpy as np
import pytest

from sci_lib_demo import math


class TestMathFunctions:
    """Test class for mathematical functions."""

    def test_dot_product_vectors(self):
        """Test dot product with Python vectors."""
        a = [1.0, 2.0, 3.0]
        b = [4.0, 5.0, 6.0]
        result = math.dot_product(a, b)
        expected = 1.0 * 4.0 + 2.0 * 5.0 + 3.0 * 6.0
        assert result == expected

    def test_dot_product_numpy(self):
        """Test dot product with numpy arrays."""
        a = np.array([1.0, 2.0, 3.0])
        b = np.array([4.0, 5.0, 6.0])
        result = math.dot_product(a, b)
        expected = 1.0 * 4.0 + 2.0 * 5.0 + 3.0 * 6.0
        assert result == expected

    def test_dot_product_size_mismatch(self):
        """Test dot product with mismatched vector sizes."""
        a = [1.0, 2.0]
        b = [1.0, 2.0, 3.0]
        with pytest.raises(ValueError):
            math.dot_product(a, b)

    def test_vector_add_vectors(self):
        """Test vector addition with Python vectors."""
        a = [1.0, 2.0, 3.0]
        b = [4.0, 5.0, 6.0]
        result = math.vector_add(a, b)
        expected = [5.0, 7.0, 9.0]
        assert result == expected

    def test_vector_add_numpy(self):
        """Test vector addition with numpy arrays."""
        a = np.array([1.0, 2.0, 3.0])
        b = np.array([4.0, 5.0, 6.0])
        result = math.vector_add(a, b)
        expected = np.array([5.0, 7.0, 9.0])
        np.testing.assert_array_equal(result, expected)

    def test_vector_scale_vectors(self):
        """Test vector scaling with Python vectors."""
        vec = [1.0, 2.0, 3.0]
        scalar = 2.0
        result = math.vector_scale(vec, scalar)
        expected = [2.0, 4.0, 6.0]
        assert result == expected

    def test_vector_scale_numpy(self):
        """Test vector scaling with numpy arrays."""
        vec = np.array([1.0, 2.0, 3.0])
        scalar = 2.0
        result = math.vector_scale(vec, scalar)
        expected = np.array([2.0, 4.0, 6.0])
        np.testing.assert_array_equal(result, expected)

    def test_mean(self):
        """Test mean calculation."""
        data = [1.0, 2.0, 3.0, 4.0, 5.0]
        result = math.mean(data)
        expected = 3.0
        assert result == expected

    def test_mean_empty(self):
        """Test mean with empty data."""
        with pytest.raises(ValueError):
            math.mean([])

    def test_variance(self):
        """Test variance calculation."""
        data = [1.0, 2.0, 3.0, 4.0, 5.0]
        result = math.variance(data)
        expected = 2.0  # variance of [1,2,3,4,5]
        assert abs(result - expected) < 1e-10

    def test_standard_deviation(self):
        """Test standard deviation calculation."""
        data = [1.0, 2.0, 3.0, 4.0, 5.0]
        result = math.standard_deviation(data)
        expected = np.sqrt(2.0)
        assert abs(result - expected) < 1e-10

    def test_exp_fast_vectors(self):
        """Test fast exponential with Python vectors."""
        x = [0.0, 1.0, 2.0]
        result = math.exp_fast(x)
        expected = [np.exp(0.0), np.exp(1.0), np.exp(2.0)]
        assert len(result) == len(expected)
        for r, e in zip(result, expected, strict=False):
            assert abs(r - e) < 1e-10

    def test_exp_fast_numpy(self):
        """Test fast exponential with numpy arrays."""
        x = np.array([0.0, 1.0, 2.0])
        result = math.exp_fast(x)
        expected = np.exp(x)
        np.testing.assert_array_almost_equal(result, expected)

    def test_log_fast_vectors(self):
        """Test fast logarithm with Python vectors."""
        x = [1.0, np.e, np.e**2]
        result = math.log_fast(x)
        expected = [0.0, 1.0, 2.0]
        assert len(result) == len(expected)
        for r, e in zip(result, expected, strict=False):
            assert abs(r - e) < 1e-10

    def test_log_fast_numpy(self):
        """Test fast logarithm with numpy arrays."""
        x = np.array([1.0, np.e, np.e**2])
        result = math.log_fast(x)
        expected = np.log(x)
        np.testing.assert_array_almost_equal(result, expected)

    def test_log_fast_negative(self):
        """Test log with negative values."""
        x = [-1.0, 1.0]
        with pytest.raises(ValueError):
            math.log_fast(x)

    def test_matrix_multiply(self):
        """Test matrix multiplication."""
        a = [[1.0, 2.0], [3.0, 4.0]]
        b = [[5.0, 6.0], [7.0, 8.0]]
        result = [[0.0, 0.0], [0.0, 0.0]]
        math.matrix_multiply(a, b, result)
        expected = [[19.0, 22.0], [43.0, 50.0]]
        assert result == expected
