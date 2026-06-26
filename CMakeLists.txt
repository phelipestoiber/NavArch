cmake_minimum_required(VERSION 3.20)
project(NavArch VERSION 0.01.00 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Encontrar as dependências via Conan
find_package(Eigen3 REQUIRED)
find_package(spdlog REQUIRED)
find_package(GTest REQUIRED)
find_package(pybind11 REQUIRED)

# Habilitar testes globais
enable_testing()

# Incluir subdiretórios
add_subdirectory(src)
add_subdirectory(bindings)
add_subdirectory(tests)
