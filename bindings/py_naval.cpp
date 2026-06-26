#include <pybind11/pybind11.h>
#include "naval/core/components.hpp"
#include "naval/geometry/parametric.hpp"

namespace py = pybind11;

PYBIND11_MODULE(_naval, m) {
    m.doc() = "NavArch C++ kernel bindings";

    // Expor a classe Hull
    py::class_<naval::core::Hull>(m, "Hull")
        .def(py::init<>())
        .def("load_from_stl", &naval::core::Hull::load_from_stl);

    // Expor a função generate_wigley
    m.def("generate_wigley", &naval::geometry::generate_wigley,
          py::arg("L"), py::arg("B"), py::arg("T"),
          py::arg("nx") = 40, py::arg("nz") = 20,
          "Gera um casco de Wigley parametrico");
}
