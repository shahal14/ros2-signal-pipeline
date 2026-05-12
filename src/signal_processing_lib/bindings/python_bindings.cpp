#include <pybind11/pybind11.h>
#include "signal_processing/moving_average.hpp"
#include "signal_processing/low_pass_filter.hpp"

namespace py = pybind11;

PYBIND11_MODULE(signal_processing_py, m) {
  m.doc() = "Signal processing filters: int and float";

  // MovingAverage for int
  py::class_<MovingAverage<int>>(m, "MovingAverageInt")
    .def(py::init<size_t>())
    .def("update", &MovingAverage<int>::update)
    .def("reset",  &MovingAverage<int>::reset);

  // MovingAverage for float
  py::class_<MovingAverage<float>>(m, "MovingAverageFloat")
    .def(py::init<size_t>())
    .def("update", &MovingAverage<float>::update)
    .def("reset",  &MovingAverage<float>::reset);

  // LowPassFilter for int
  py::class_<LowPassFilter<int>>(m, "LowPassFilterInt")
    .def(py::init<double>())
    .def("update", &LowPassFilter<int>::update)
    .def("reset",  &LowPassFilter<int>::reset);

  // LowPassFilter for float
  py::class_<LowPassFilter<float>>(m, "LowPassFilterFloat")
    .def(py::init<double>())
    .def("update", &LowPassFilter<float>::update)
    .def("reset",  &LowPassFilter<float>::reset);
}