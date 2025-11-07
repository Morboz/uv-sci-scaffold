#include "data_processing.hpp"

#include <cmath>
#include <numeric>
#include <stdexcept>

namespace sci_lib_demo {

std::vector<double> DataProcessing::filter(const std::vector<double>& data,
                                           std::function<bool(double)> predicate) {
    validate_data(data);

    std::vector<double> result;
    result.reserve(data.size());

    for (double value : data) {
        if (predicate(value)) {
            result.push_back(value);
        }
    }

    return result;
}

std::vector<double> DataProcessing::transform(const std::vector<double>& data,
                                              std::function<double(double)> operation) {
    validate_data(data);

    std::vector<double> result(data.size());
    std::transform(data.begin(), data.end(), result.begin(), operation);

    return result;
}

std::vector<double> DataProcessing::moving_average(const std::vector<double>& data,
                                                   size_t window_size) {
    validate_data(data);
    validate_window_size(data.size(), window_size);

    std::vector<double> result;
    result.reserve(data.size() - window_size + 1);

    // Use sliding window approach for O(n) complexity
    double window_sum = std::accumulate(data.begin(), data.begin() + window_size, 0.0);
    result.push_back(window_sum / static_cast<double>(window_size));

    for (size_t i = window_size; i < data.size(); ++i) {
        window_sum += data[i] - data[i - window_size];
        result.push_back(window_sum / static_cast<double>(window_size));
    }

    return result;
}

std::vector<double> DataProcessing::moving_variance(const std::vector<double>& data,
                                                    size_t window_size) {
    validate_data(data);
    validate_window_size(data.size(), window_size);

    std::vector<double> result;
    result.reserve(data.size() - window_size + 1);

    for (size_t i = 0; i <= data.size() - window_size; ++i) {
        auto window_start = data.begin() + i;
        auto window_end = window_start + window_size;

        double mean =
            std::accumulate(window_start, window_end, 0.0) / static_cast<double>(window_size);

        double sum_sq_diff = 0.0;
        for (auto it = window_start; it != window_end; ++it) {
            double diff = *it - mean;
            sum_sq_diff += diff * diff;
        }

        result.push_back(sum_sq_diff / static_cast<double>(window_size));
    }

    return result;
}

std::vector<double> DataProcessing::normalize_min_max(const std::vector<double>& data) {
    validate_data(data);

    if (data.size() == 1) {
        return {0.0};
    }

    auto [min_it, max_it] = std::minmax_element(data.begin(), data.end());
    double min_val = *min_it;
    double max_val = *max_it;

    if (max_val == min_val) {
        return std::vector<double>(data.size(), 0.0);
    }

    std::vector<double> result(data.size());
    double range = max_val - min_val;

    for (size_t i = 0; i < data.size(); ++i) {
        result[i] = (data[i] - min_val) / range;
    }

    return result;
}

std::vector<double> DataProcessing::normalize_z_score(const std::vector<double>& data) {
    validate_data(data);

    if (data.size() == 1) {
        return {0.0};
    }

    double mean = std::accumulate(data.begin(), data.end(), 0.0) / static_cast<double>(data.size());

    double sum_sq_diff = 0.0;
    for (double value : data) {
        double diff = value - mean;
        sum_sq_diff += diff * diff;
    }

    double std_dev = std::sqrt(sum_sq_diff / static_cast<double>(data.size()));

    if (std_dev == 0.0) {
        return std::vector<double>(data.size(), 0.0);
    }

    std::vector<double> result(data.size());
    for (size_t i = 0; i < data.size(); ++i) {
        result[i] = (data[i] - mean) / std_dev;
    }

    return result;
}

double DataProcessing::linear_interpolate(double x0, double y0, double x1, double y1, double x) {
    if (x1 == x0) {
        throw std::invalid_argument("x0 and x1 must be different");
    }

    return y0 + (y1 - y0) * (x - x0) / (x1 - x0);
}

std::vector<double> DataProcessing::resample(const std::vector<double>& data, size_t new_size) {
    validate_data(data);

    if (new_size == 0) {
        throw std::invalid_argument("New size must be greater than 0");
    }

    if (data.size() == 1) {
        return std::vector<double>(new_size, data[0]);
    }

    std::vector<double> result(new_size);
    double scale_factor = static_cast<double>(data.size() - 1) / static_cast<double>(new_size - 1);

    for (size_t i = 0; i < new_size; ++i) {
        double source_pos = i * scale_factor;
        size_t lower_index = static_cast<size_t>(std::floor(source_pos));
        size_t upper_index = std::min(lower_index + 1, data.size() - 1);
        double fraction = source_pos - static_cast<double>(lower_index);

        if (lower_index == upper_index) {
            result[i] = data[lower_index];
        } else {
            result[i] =
                linear_interpolate(static_cast<double>(lower_index), data[lower_index],
                                   static_cast<double>(upper_index), data[upper_index], source_pos);
        }
    }

    return result;
}

void DataProcessing::validate_data(const std::vector<double>& data) {
    if (data.empty()) {
        throw std::invalid_argument("Data vector cannot be empty");
    }
}

void DataProcessing::validate_window_size(size_t data_size, size_t window_size) {
    if (window_size == 0) {
        throw std::invalid_argument("Window size must be greater than 0");
    }
    if (window_size > data_size) {
        throw std::invalid_argument("Window size cannot be larger than data size");
    }
}

}  // namespace sci_lib_demo
