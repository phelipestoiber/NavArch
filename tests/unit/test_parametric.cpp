#include <gtest/gtest.h>
#include "naval/geometry/parametric.hpp"

TEST(ParametricGeometryTest, WigleyMeshSize) {
    int nx = 40;
    int nz = 20;
    double L = 10.0;
    double B = 2.0;
    double T = 1.0;

    auto hull = naval::geometry::generate_wigley(L, B, T, nx, nz);

    const auto& vertices = hull.get_vertices();
    const auto& faces = hull.get_faces();

    // Verificações de tamanho
    int expected_vertices = 2 * (nx + 1) * (nz + 1);
    int expected_faces = 4 * nx * nz + 2 * nx;

    EXPECT_EQ(vertices.rows(), expected_vertices);
    EXPECT_EQ(faces.rows(), expected_faces);

    // Verificar se as dimensões são respeitadas (limites)
    double max_x = vertices.col(0).maxCoeff();
    double min_x = vertices.col(0).minCoeff();
    double max_y = vertices.col(1).maxCoeff();
    double min_y = vertices.col(1).minCoeff();
    double max_z = vertices.col(2).maxCoeff();
    double min_z = vertices.col(2).minCoeff();

    EXPECT_NEAR(max_x, L / 2.0, 1e-7);
    EXPECT_NEAR(min_x, -L / 2.0, 1e-7);
    EXPECT_NEAR(max_y, B / 2.0, 1e-7);
    EXPECT_NEAR(min_y, -B / 2.0, 1e-7);
    EXPECT_NEAR(max_z, 0.0, 1e-7);
    EXPECT_NEAR(min_z, -T, 1e-7);
}
