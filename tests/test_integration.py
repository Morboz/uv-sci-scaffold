"""Integration tests for the library."""

import numpy as np

from sci_lib_demo import data, math


class TestIntegration:
    """Test class for integration scenarios."""

    def test_data_processing_pipeline(self):
        """Test a complete data processing pipeline."""
        # Generate sample data
        original_data = [1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0, 9.0, 10.0]

        # Step 1: Filter data (keep values > 3)
        filtered_data = data.filter(original_data, lambda x: x > 3.0)
        assert filtered_data == [4.0, 5.0, 6.0, 7.0, 8.0, 9.0, 10.0]

        # Step 2: Transform data (multiply by 2)
        transformed_data = data.transform(filtered_data, lambda x: x * 2.0)
        assert transformed_data == [8.0, 10.0, 12.0, 14.0, 16.0, 18.0, 20.0]

        # Step 3: Calculate statistics
        mean_val = math.mean(transformed_data)
        std_val = math.standard_deviation(transformed_data)

        expected_mean = 14.0
        assert abs(mean_val - expected_mean) < 1e-10
        assert std_val > 0  # Should have some variance

    def test_normalization_and_statistics(self):
        """Test normalization combined with statistical operations."""
        # Sample data
        raw_data = [10.0, 20.0, 30.0, 40.0, 50.0]

        # Normalize using min-max
        normalized_data = data.normalize_min_max(raw_data)

        # Check that normalized data is in [0, 1] range
        for value in normalized_data:
            assert 0.0 <= value <= 1.0

        # Calculate statistics on normalized data
        mean_normalized = math.mean(normalized_data)
        math.standard_deviation(normalized_data)

        # Verify mean is around 0.5 for symmetric data
        assert abs(mean_normalized - 0.5) < 1e-10

        # Z-score normalization
        z_score_data = data.normalize_z_score(raw_data)

        # For z-score normalized data, mean should be ~0 and std should be ~1
        mean_z = math.mean(z_score_data)
        std_z = math.standard_deviation(z_score_data)

        assert abs(mean_z) < 1e-10  # Mean should be approximately 0
        assert abs(std_z - 1.0) < 1e-10  # Std should be approximately 1

    def test_moving_operations_with_math_functions(self):
        """Test moving averages combined with math operations."""
        # Create sample data
        time_series = [1.0, 3.0, 2.0, 5.0, 4.0, 6.0, 3.0, 7.0, 5.0, 8.0]

        # Calculate moving average
        window_size = 3
        ma_result = data.moving_average(time_series, window_size)

        # Calculate moving variance
        mv_result = data.moving_variance(time_series, window_size)

        # Verify lengths
        assert len(ma_result) == len(time_series) - window_size + 1
        assert len(mv_result) == len(time_series) - window_size + 1

        # Test that variance is non-negative
        for var in mv_result:
            assert var >= 0.0

        # Calculate statistics on moving averages
        ma_mean = math.mean(ma_result)
        ma_std = math.standard_deviation(ma_result)

        assert ma_mean > 0.0
        assert ma_std >= 0.0

    def test_vector_operations_with_numpy_arrays(self):
        """Test vector operations using numpy arrays."""
        # Create numpy arrays
        a = np.array([1.0, 2.0, 3.0, 4.0, 5.0])
        b = np.array([5.0, 4.0, 3.0, 2.0, 1.0])

        # Vector operations
        sum_result = math.vector_add(a, b)
        dot_result = math.dot_product(a, b)

        # Verify results
        expected_sum = np.array([6.0, 6.0, 6.0, 6.0, 6.0])
        np.testing.assert_array_equal(sum_result, expected_sum)

        expected_dot = 35.0  # 1*5 + 2*4 + 3*3 + 4*2 + 5*1
        assert dot_result == expected_dot

        # Scale the sum
        scaled_sum = math.vector_scale(sum_result, 2.0)
        expected_scaled = np.array([12.0, 12.0, 12.0, 12.0, 12.0])
        np.testing.assert_array_equal(scaled_sum, expected_scaled)

    def test_exponential_logarithm_operations(self):
        """Test exponential and logarithm operations."""
        # Sample positive data
        original_data = np.array([0.5, 1.0, 1.5, 2.0, 2.5])

        # Apply exponential
        exp_result = math.exp_fast(original_data)

        # Apply logarithm to get back to original (approximately)
        log_result = math.log_fast(exp_result)

        # Verify we get back to original values
        np.testing.assert_array_almost_equal(log_result, original_data, decimal=10)

        # Test with Python lists
        list_data = [0.5, 1.0, 1.5, 2.0, 2.5]
        exp_list = math.exp_fast(list_data)
        log_list = math.log_fast(exp_list)

        for original, recovered in zip(list_data, log_list, strict=False):
            assert abs(original - recovered) < 1e-10

    def test_resampling_and_interpolation(self):
        """Test resampling combined with interpolation."""
        # Original data points
        original_data = [0.0, 10.0, 20.0, 30.0]

        # Upsample to more points
        upsampled = data.resample(original_data, 7)
        assert len(upsampled) == 7

        # Check that endpoints are preserved
        assert abs(upsampled[0] - original_data[0]) < 1e-10
        assert abs(upsampled[-1] - original_data[-1]) < 1e-10

        # Test that resampled data is monotonic (for this input)
        for i in range(1, len(upsampled)):
            assert upsampled[i] >= upsampled[i - 1]

        # Downsample back
        downsampled = data.resample(upsampled, 4)
        assert len(downsampled) == 4

        # Check that endpoints are still preserved
        assert abs(downsampled[0] - original_data[0]) < 1e-10
        assert abs(downsampled[-1] - original_data[-1]) < 1e-10

    def test_performance_comparison_simple(self):
        """Simple performance test to verify C++ implementation works."""
        # Create larger dataset
        large_data = list(range(1000))

        # Test dot product
        result = math.dot_product(large_data, large_data)
        expected = sum(x * x for x in large_data)
        assert result == expected

        # Test mean calculation
        mean_result = math.mean(large_data)
        expected_mean = sum(large_data) / len(large_data)
        assert mean_result == expected_mean

        # Test vector operations
        scaled_data = math.vector_scale(large_data.copy(), 2.0)
        expected_scaled = [x * 2.0 for x in large_data]
        assert scaled_data == expected_scaled
