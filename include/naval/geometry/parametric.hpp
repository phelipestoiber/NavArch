#pragma once
#include "naval/core/components.hpp"

namespace naval::geometry {

// Gera um casco de Wigley paramétrico como um objeto Hull
// L: comprimento, B: boca, T: calado
// nx, nz: número de subdivisões para a geração da malha
naval::core::Hull generate_wigley(double L, double B, double T, int nx = 40, int nz = 20);

} // namespace naval::geometry
