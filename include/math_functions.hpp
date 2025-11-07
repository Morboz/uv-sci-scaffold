#pragma once

#include <cmath>
#include <vector>

namespace sci_lib_demo {

// High-performance mathematical operations
class MathFunctions {
  public:
    // Vector operations with SIMD optimizations
    static double dot_product(const std::vector<double>& a, const std::vector<double>& b);

    static void vector_add(const std::vector<double>& a, const std::vector<double>& b,
                           std::vector<double>& result);

    static void vector_scale(std::vector<double>& vec, double scalar);

    // Matrix operations
    static void matrix_multiply(const std::vector<std::vector<double>>& a,
                                const std::vector<std::vector<double>>& b,
                                std::vector<std::vector<double>>& result);

    // Statistical functions
    static double mean(const std::vector<double>& data);
    static double variance(const std::vector<double>& data);
    static double standard_deviation(const std::vector<double>& data);

    // Specialized mathematical functions
    static std::vector<double> exp_fast(const std::vector<double>& x);
    static std::vector<double> log_fast(const std::vector<double>& x);

  private:
    // Helper functions for internal computations
    static bool validate_vector_size(const std::vector<double>& a, const std::vector<double>& b);
};

}  // namespace sci_lib_demo
