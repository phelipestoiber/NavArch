pybind11_add_module(_naval py_naval.cpp)
target_link_libraries(_naval PRIVATE naval_core naval_geometry)
