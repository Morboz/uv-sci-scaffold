"""Test data processing functions."""

import numpy as np
import pytest

from sci_lib_demo import data


class TestDataProcessing:
    """Test class for data processing functions."""

    def test_filter_vectors(self):
        """Test data filtering with Python vectors."""
        input_data = [1.0, 2.0, 3.0, 4.0, 5.0]
        result = data.filter(input_data, lambda x: x > 3.0)
        expected = [4.0, 5.0]
        assert result == expected

    def test_filter_numpy(self):
        """Test data filtering with numpy arrays."""
        input_data = np.array([1.0, 2.0, 3.0, 4.0, 5.0])
        result = data.filter(input_data, lambda x: x > 3.0)
        expected = np.array([4.0, 5.0])
        np.testing.assert_array_equal(result, expected)

    def test_transform_vectors(self):
        """Test data transformation with Python vectors."""
        input_data = [1.0, 2.0, 3.0]
        result = data.transform(input_data, lambda x: x * 2.0)
        expected = [2.0, 4.0, 6.0]
        assert result == expected

    def test_transform_numpy(self):
        """Test data transformation with numpy arrays."""
        input_data = np.array([1.0, 2.0, 3.0])
        result = data.transform(input_data, lambda x: x * 2.0)
        expected = np.array([2.0, 4.0, 6.0])
        np.testing.assert_array_equal(result, expected)

    def test_moving_average(self):
        """Test moving average calculation."""
        input_data = [1.0, 2.0, 3.0, 4.0, 5.0]
        window_size = 3
        result = data.moving_average(input_data, window_size)
        expected = [2.0, 3.0, 4.0]  # (1+2+3)/3, (2+3+4)/3, (3+4+5)/3
        assert result == expected

    def test_moving_average_full_window(self):
        """Test moving average with window size equal to data length."""
        input_data = [1.0, 2.0, 3.0]
        window_size = 3
        result = data.moving_average(input_data, window_size)
        expected = [2.0]
        assert result == expected

    def test_moving_variance(self):
        """Test moving variance calculation."""
        input_data = [1.0, 2.0, 3.0, 4.0, 5.0]
        window_size = 3
        result = data.moving_variance(input_data, window_size)
        # variance of [1,2,3] = 2/3, [2,3,4] = 2/3, [3,4,5] = 2/3
        expected = [2.0 / 3.0, 2.0 / 3.0, 2.0 / 3.0]
        assert len(result) == len(expected)
        for r, e in zip(result, expected, strict=False):
            assert abs(r - e) < 1e-10

    def test_moving_variance_invalid_window(self):
        """Test moving variance with invalid window size."""
        input_data = [1.0, 2.0, 3.0]
        window_size = 4  # larger than data size
        with pytest.raises(ValueError):
            data.moving_variance(input_data, window_size)

    def test_normalize_min_max(self):
        """Test min-max normalization."""
        input_data = [1.0, 2.0, 3.0, 4.0, 5.0]
        result = data.normalize_min_max(input_data)
        expected = [0.0, 0.25, 0.5, 0.75, 1.0]
        assert len(result) == len(expected)
        for r, e in zip(result, expected, strict=False):
            assert abs(r - e) < 1e-10

    def test_normalize_min_max_single_value(self):
        """Test min-max normalization with single value."""
        input_data = [5.0]
        result = data.normalize_min_max(input_data)
        expected = [0.0]
        assert result == expected

    def test_normalize_z_score(self):
        """Test z-score normalization."""
        input_data = [1.0, 2.0, 3.0, 4.0, 5.0]
        result = data.normalize_z_score(input_data)
        # Calculate expected manually: mean=3, std=sqrt(2)
        mean = 3.0
        std = np.sqrt(2.0)
        expected = [(x - mean) / std for x in input_data]
        assert len(result) == len(expected)
        for r, e in zip(result, expected, strict=False):
            assert abs(r - e) < 1e-10

    def test_normalize_z_score_single_value(self):
        """Test z-score normalization with single value."""
        input_data = [5.0]
        result = data.normalize_z_score(input_data)
        expected = [0.0]
        assert result == expected

    def test_linear_interpolate(self):
        """Test linear interpolation."""
        x0, y0 = 0.0, 0.0
        x1, y1 = 2.0, 4.0
        x = 1.0
        result = data.linear_interpolate(x0, y0, x1, y1, x)
        expected = 2.0  # midpoint
        assert result == expected

    def test_linear_interpolate_same_x(self):
        """Test linear interpolation with same x values."""
        x0, y0 = 1.0, 2.0
        x1, y1 = 1.0, 4.0
        x = 1.0
        with pytest.raises(ValueError):
            data.linear_interpolate(x0, y0, x1, y1, x)

    def test_resample_upsample(self):
        """Test resampling to larger size."""
        input_data = [1.0, 3.0]
        new_size = 4
        result = data.resample(input_data, new_size)
        assert len(result) == new_size
        # Check endpoints
        assert abs(result[0] - 1.0) < 1e-10
        assert abs(result[-1] - 3.0) < 1e-10

    def test_resample_downsample(self):
        """Test resampling to smaller size."""
        input_data = [1.0, 2.0, 3.0, 4.0]
        new_size = 2
        result = data.resample(input_data, new_size)
        assert len(result) == new_size
        # Check endpoints
        assert abs(result[0] - 1.0) < 1e-10
        assert abs(result[-1] - 4.0) < 1e-10

    def test_resample_single_value(self):
        """Test resampling single value."""
        input_data = [5.0]
        new_size = 5
        result = data.resample(input_data, new_size)
        expected = [5.0] * new_size
        assert result == expected

    def test_resample_zero_size(self):
        """Test resampling to zero size."""
        input_data = [1.0, 2.0, 3.0]
        new_size = 0
        with pytest.raises(ValueError):
            data.resample(input_data, new_size)

    def test_empty_data_error(self):
        """Test that empty data raises ValueError."""
        with pytest.raises(ValueError):
            data.filter([], lambda x: True)
        with pytest.raises(ValueError):
            data.transform([], lambda x: x)
        with pytest.raises(ValueError):
            data.normalize_min_max([])
        with pytest.raises(ValueError):
            data.normalize_z_score([])
        with pytest.raises(ValueError):
            data.resample([], 5)
