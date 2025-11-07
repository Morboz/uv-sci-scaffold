#include <pybind11/numpy.h>
#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

#include "data_processing.hpp"
#include "math_functions.hpp"

namespace py = pybind11;
using namespace sci_lib_demo;

// Helper function to convert numpy array to std::vector<double>
std::vector<double> numpy_to_vector(py::array_t<double> input) {
    py::buffer_info buf_info = input.request();
    if (buf_info.ndim != 1) {
        throw std::runtime_error("Input must be a 1D array");
    }

    return std::vector<double>(static_cast<double*>(buf_info.ptr),
                               static_cast<double*>(buf_info.ptr) + buf_info.size);
}

// Helper function to convert std::vector<double> to numpy array
py::array_t<double> vector_to_numpy(const std::vector<double>& vec) {
    return py::array_t<double>(vec.size(), vec.data());
}

PYBIND11_MODULE(sci_lib_demo, m) {
    m.doc() = "High-performance scientific computing library with C++ core";

    // Math functions module
    py::module math_module = m.def_submodule("math", "Mathematical operations");

    math_module.def(
        "dot_product",
        [](const std::vector<double>& a, const std::vector<double>& b) {
            return MathFunctions::dot_product(a, b);
        },
        py::arg("a"), py::arg("b"), "Compute dot product of two vectors");

    math_module.def(
        "dot_product",
        [](py::array_t<double> a, py::array_t<double> b) {
            return MathFunctions::dot_product(numpy_to_vector(a), numpy_to_vector(b));
        },
        py::arg("a"), py::arg("b"), "Compute dot product of two numpy arrays");

    math_module.def(
        "vector_add",
        [](const std::vector<double>& a, const std::vector<double>& b) {
            std::vector<double> result;
            MathFunctions::vector_add(a, b, result);
            return result;
        },
        py::arg("a"), py::arg("b"), "Add two vectors element-wise");

    math_module.def(
        "vector_add",
        [](py::array_t<double> a, py::array_t<double> b) {
            std::vector<double> result;
            MathFunctions::vector_add(numpy_to_vector(a), numpy_to_vector(b), result);
            return vector_to_numpy(result);
        },
        py::arg("a"), py::arg("b"), "Add two numpy arrays element-wise");

    math_module.def(
        "vector_scale",
        [](std::vector<double>& vec, double scalar) {
            MathFunctions::vector_scale(vec, scalar);
            return vec;
        },
        py::arg("vec"), py::arg("scalar"), "Scale a vector by a scalar value");

    math_module.def(
        "vector_scale",
        [](py::array_t<double> vec, double scalar) {
            auto result_vec = numpy_to_vector(vec);
            MathFunctions::vector_scale(result_vec, scalar);
            return vector_to_numpy(result_vec);
        },
        py::arg("vec"), py::arg("scalar"), "Scale a numpy array by a scalar value");

    math_module.def(
        "matrix_multiply",
        [](const py::list& a, const py::list& b, py::list& result) {
            // Convert input matrices to C++ vectors
            std::vector<std::vector<double>> cpp_a, cpp_b;
            for (auto row : a) {
                std::vector<double> cpp_row;
                for (auto val : row) {
                    cpp_row.push_back(val.cast<double>());
                }
                cpp_a.push_back(cpp_row);
            }
            for (auto row : b) {
                std::vector<double> cpp_row;
                for (auto val : row) {
                    cpp_row.push_back(val.cast<double>());
                }
                cpp_b.push_back(cpp_row);
            }

            // Create result matrix
            std::vector<std::vector<double>> cpp_result;

            // Call the C++ function
            MathFunctions::matrix_multiply(cpp_a, cpp_b, cpp_result);

            // Clear the result list using Python's clear method
            result.attr("clear")();

            // Build the result list
            for (const auto& row : cpp_result) {
                py::list py_row;
                for (double val : row) {
                    py_row.append(val);
                }
                result.append(py_row);
            }
        },
        py::arg("a"), py::arg("b"), py::arg("result"), "Multiply two matrices");

    math_module.def("mean", &MathFunctions::mean, py::arg("data"), "Compute arithmetic mean");

    math_module.def("variance", &MathFunctions::variance, py::arg("data"), "Compute variance");

    math_module.def("standard_deviation", &MathFunctions::standard_deviation, py::arg("data"),
                    "Compute standard deviation");

    math_module.def(
        "exp_fast", [](const std::vector<double>& x) { return MathFunctions::exp_fast(x); },
        py::arg("x"), "Fast exponential function");

    math_module.def(
        "exp_fast",
        [](py::array_t<double> x) {
            return vector_to_numpy(MathFunctions::exp_fast(numpy_to_vector(x)));
        },
        py::arg("x"), "Fast exponential function for numpy arrays");

    math_module.def(
        "log_fast", [](const std::vector<double>& x) { return MathFunctions::log_fast(x); },
        py::arg("x"), "Fast logarithm function");

    math_module.def(
        "log_fast",
        [](py::array_t<double> x) {
            return vector_to_numpy(MathFunctions::log_fast(numpy_to_vector(x)));
        },
        py::arg("x"), "Fast logarithm function for numpy arrays");

    // Data processing module
    py::module data_module = m.def_submodule("data", "Data processing operations");

    data_module.def(
        "filter",
        [](const std::vector<double>& data, py::function predicate) {
            return DataProcessing::filter(
                data, [predicate](double x) { return predicate(x).cast<bool>(); });
        },
        py::arg("data"), py::arg("predicate"), "Filter data using a predicate function");

    data_module.def(
        "filter",
        [](py::array_t<double> data, py::function predicate) {
            return vector_to_numpy(DataProcessing::filter(
                numpy_to_vector(data),
                [predicate](double x) { return predicate(x).cast<bool>(); }));
        },
        py::arg("data"), py::arg("predicate"), "Filter numpy array using a predicate function");

    data_module.def(
        "transform",
        [](const std::vector<double>& data, py::function operation) {
            return DataProcessing::transform(
                data, [operation](double x) { return operation(x).cast<double>(); });
        },
        py::arg("data"), py::arg("operation"), "Transform data using an operation function");

    data_module.def(
        "transform",
        [](py::array_t<double> data, py::function operation) {
            return vector_to_numpy(DataProcessing::transform(
                numpy_to_vector(data),
                [operation](double x) { return operation(x).cast<double>(); }));
        },
        py::arg("data"), py::arg("operation"), "Transform numpy array using an operation function");

    data_module.def("moving_average", &DataProcessing::moving_average, py::arg("data"),
                    py::arg("window_size"), "Compute moving average");

    data_module.def("moving_variance", &DataProcessing::moving_variance, py::arg("data"),
                    py::arg("window_size"), "Compute moving variance");

    data_module.def("normalize_min_max", &DataProcessing::normalize_min_max, py::arg("data"),
                    "Normalize data to [0, 1] range using min-max scaling");

    data_module.def("normalize_z_score", &DataProcessing::normalize_z_score, py::arg("data"),
                    "Normalize data using z-score standardization");

    data_module.def("linear_interpolate", &DataProcessing::linear_interpolate, py::arg("x0"),
                    py::arg("y0"), py::arg("x1"), py::arg("y1"), py::arg("x"),
                    "Perform linear interpolation");

    data_module.def("resample", &DataProcessing::resample, py::arg("data"), py::arg("new_size"),
                    "Resample data to a new size");
}
