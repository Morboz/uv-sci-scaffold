#include "math_functions.hpp"

#include <immintrin.h>

#include <algorithm>
#include <stdexcept>

namespace sci_lib_demo {

double MathFunctions::dot_product(const std::vector<double>& a, const std::vector<double>& b) {
    if (!validate_vector_size(a, b)) {
        throw std::invalid_argument("Vector sizes must match");
    }

    const size_t n = a.size();
    double result = 0.0;

    // SIMD optimization for large vectors
    if (n >= 4) {
        size_t i = 0;
        __m256d sum = _mm256_setzero_pd();

        // Process 4 elements at a time
        for (; i + 3 < n; i += 4) {
            __m256d va = _mm256_loadu_pd(&a[i]);
            __m256d vb = _mm256_loadu_pd(&b[i]);
            sum = _mm256_fmadd_pd(va, vb, sum);
        }

        // Horizontal sum of SIMD result
        double temp[4];
        _mm256_storeu_pd(temp, sum);
        result = temp[0] + temp[1] + temp[2] + temp[3];

        // Process remaining elements
        for (; i < n; ++i) {
            result += a[i] * b[i];
        }
    } else {
        // Small vectors - simple loop
        for (size_t i = 0; i < n; ++i) {
            result += a[i] * b[i];
        }
    }

    return result;
}

void MathFunctions::vector_add(const std::vector<double>& a, const std::vector<double>& b,
                               std::vector<double>& result) {
    if (!validate_vector_size(a, b)) {
        throw std::invalid_argument("Vector sizes must match");
    }

    const size_t n = a.size();
    result.resize(n);

    // SIMD optimization
    if (n >= 4) {
        size_t i = 0;
        for (; i + 3 < n; i += 4) {
            __m256d va = _mm256_loadu_pd(&a[i]);
            __m256d vb = _mm256_loadu_pd(&b[i]);
            __m256d vresult = _mm256_add_pd(va, vb);
            _mm256_storeu_pd(&result[i], vresult);
        }

        // Process remaining elements
        for (; i < n; ++i) {
            result[i] = a[i] + b[i];
        }
    } else {
        // Small vectors - simple loop
        for (size_t i = 0; i < n; ++i) {
            result[i] = a[i] + b[i];
        }
    }
}

void MathFunctions::vector_scale(std::vector<double>& vec, double scalar) {
    const size_t n = vec.size();

    if (n >= 4) {
        __m256d vscale = _mm256_set1_pd(scalar);
        size_t i = 0;

        for (; i + 3 < n; i += 4) {
            __m256d v = _mm256_loadu_pd(&vec[i]);
            __m256d vresult = _mm256_mul_pd(v, vscale);
            _mm256_storeu_pd(&vec[i], vresult);
        }

        // Process remaining elements
        for (; i < n; ++i) {
            vec[i] *= scalar;
        }
    } else {
        // Small vectors - simple loop
        for (size_t i = 0; i < n; ++i) {
            vec[i] *= scalar;
        }
    }
}

void MathFunctions::matrix_multiply(const std::vector<std::vector<double>>& a,
                                    const std::vector<std::vector<double>>& b,
                                    std::vector<std::vector<double>>& result) {
    if (a.empty() || b.empty()) {
        throw std::invalid_argument("Matrices cannot be empty");
    }

    const size_t rows_a = a.size();
    const size_t cols_a = a[0].size();
    const size_t rows_b = b.size();
    const size_t cols_b = b[0].size();

    if (cols_a != rows_b) {
        throw std::invalid_argument("Matrix dimensions are incompatible");
    }

    // Initialize result matrix
    result.resize(rows_a, std::vector<double>(cols_b, 0.0));

    // Optimized matrix multiplication
    for (size_t i = 0; i < rows_a; ++i) {
        for (size_t k = 0; k < cols_a; ++k) {
            const double a_ik = a[i][k];
            if (a_ik != 0.0) {  // Skip zero multiplications
                for (size_t j = 0; j < cols_b; ++j) {
                    result[i][j] += a_ik * b[k][j];
                }
            }
        }
    }
}

double MathFunctions::mean(const std::vector<double>& data) {
    if (data.empty()) {
        throw std::invalid_argument("Data vector cannot be empty");
    }

    double sum = 0.0;
    for (double value : data) {
        sum += value;
    }
    return sum / static_cast<double>(data.size());
}

double MathFunctions::variance(const std::vector<double>& data) {
    if (data.empty()) {
        throw std::invalid_argument("Data vector cannot be empty");
    }

    const double mu = mean(data);
    double sum_sq_diff = 0.0;

    for (double value : data) {
        const double diff = value - mu;
        sum_sq_diff += diff * diff;
    }

    return sum_sq_diff / static_cast<double>(data.size());
}

double MathFunctions::standard_deviation(const std::vector<double>& data) {
    return std::sqrt(variance(data));
}

std::vector<double> MathFunctions::exp_fast(const std::vector<double>& x) {
    std::vector<double> result(x.size());
    std::transform(x.begin(), x.end(), result.begin(), [](double val) { return std::exp(val); });
    return result;
}

std::vector<double> MathFunctions::log_fast(const std::vector<double>& x) {
    std::vector<double> result(x.size());
    std::transform(x.begin(), x.end(), result.begin(), [](double val) {
        if (val <= 0.0) {
            throw std::domain_error("Log argument must be positive");
        }
        return std::log(val);
    });
    return result;
}

bool MathFunctions::validate_vector_size(const std::vector<double>& a,
                                         const std::vector<double>& b) {
    return a.size() == b.size();
}

}  // namespace sci_lib_demo
