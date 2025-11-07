#pragma once

#include <algorithm>
#include <functional>
#include <vector>

namespace sci_lib_demo {

// High-performance data processing utilities
class DataProcessing {
  public:
    // Data filtering and transformation
    static std::vector<double> filter(const std::vector<double>& data,
                                      std::function<bool(double)> predicate);

    static std::vector<double> transform(const std::vector<double>& data,
                                         std::function<double(double)> operation);

    // Statistical operations on data windows
    static std::vector<double> moving_average(const std::vector<double>& data, size_t window_size);

    static std::vector<double> moving_variance(const std::vector<double>& data, size_t window_size);

    // Data normalization
    static std::vector<double> normalize_min_max(const std::vector<double>& data);
    static std::vector<double> normalize_z_score(const std::vector<double>& data);

    // Interpolation
    static double linear_interpolate(double x0, double y0, double x1, double y1, double x);
    static std::vector<double> resample(const std::vector<double>& data, size_t new_size);

  private:
    static void validate_data(const std::vector<double>& data);
    static void validate_window_size(size_t data_size, size_t window_size);
};

}  // namespace sci_lib_demo
