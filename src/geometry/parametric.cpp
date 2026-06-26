#include "naval/geometry/parametric.hpp"
#include <cmath>

namespace naval::geometry {

naval::core::Hull generate_wigley(double L, double B, double T, int nx, int nz) {
    // Vetores temporários para vértices e faces
    std::vector<Eigen::Vector3d> vertices_list;
    std::vector<Eigen::Vector3i> faces_list;

    // Número de pontos em X e Z
    int num_x = nx + 1;
    int num_z = nz + 1;

    // Função lambda para calcular índice no grid
    // starboard = true para boreste, false para bombordo
    auto get_vertex_index = [num_x, num_z](int i, int j, bool starboard) {
        if (starboard) {
            return i * num_z + j;
        } else {
            return num_x * num_z + i * num_z + j;
        }
    };

    // 1. Gerar Vértices
    // Boreste (Starboard)
    for (int i = 0; i < num_x; ++i) {
        double x = -L / 2.0 + i * (L / nx);
        for (int j = 0; j < num_z; ++j) {
            double z = -T + j * (T / nz);
            
            // Fórmula do casco de Wigley
            double y = 0.5 * B * (1.0 - std::pow(2.0 * x / L, 2)) * (1.0 - std::pow(z / T, 2));
            vertices_list.push_back(Eigen::Vector3d(x, y, z));
        }
    }

    // Bombordo (Port)
    for (int i = 0; i < num_x; ++i) {
        double x = -L / 2.0 + i * (L / nx);
        for (int j = 0; j < num_z; ++j) {
            double z = -T + j * (T / nz);
            
            // Fórmula do casco de Wigley (y negativo)
            double y = -0.5 * B * (1.0 - std::pow(2.0 * x / L, 2)) * (1.0 - std::pow(z / T, 2));
            vertices_list.push_back(Eigen::Vector3d(x, y, z));
        }
    }

    // 2. Gerar Faces (Triângulos)
    // Faces de Boreste (outward normal para y positivo)
    for (int i = 0; i < nx; ++i) {
        for (int j = 0; j < nz; ++j) {
            int v00 = get_vertex_index(i, j, true);
            int v10 = get_vertex_index(i + 1, j, true);
            int v01 = get_vertex_index(i, j + 1, true);
            int v11 = get_vertex_index(i + 1, j + 1, true);

            // Triângulo 1
            faces_list.push_back(Eigen::Vector3i(v00, v01, v10));
            // Triângulo 2
            faces_list.push_back(Eigen::Vector3i(v10, v01, v11));
        }
    }

    // Faces de Bombordo (outward normal para y negativo)
    for (int i = 0; i < nx; ++i) {
        for (int j = 0; j < nz; ++j) {
            int v00 = get_vertex_index(i, j, false);
            int v10 = get_vertex_index(i + 1, j, false);
            int v01 = get_vertex_index(i, j + 1, false);
            int v11 = get_vertex_index(i + 1, j + 1, false);

            // Triângulo 1 (inverso de boreste)
            faces_list.push_back(Eigen::Vector3i(v00, v10, v01));
            // Triângulo 2 (inverso de boreste)
            faces_list.push_back(Eigen::Vector3i(v10, v11, v01));
        }
    }

    // Fechamento do Convés (Deck at z = 0, ou seja, j = nz)
    for (int i = 0; i < nx; ++i) {
        int s_i = get_vertex_index(i, nz, true);
        int s_next = get_vertex_index(i + 1, nz, true);
        int p_i = get_vertex_index(i, nz, false);
        int p_next = get_vertex_index(i + 1, nz, false);

        // Triângulo 1: Boreste i, Bombordo i, Boreste i+1 (normal apontando para cima, +z)
        faces_list.push_back(Eigen::Vector3i(s_i, p_i, s_next));
        // Triângulo 2: Bombordo i, Bombordo i+1, Boreste i+1
        faces_list.push_back(Eigen::Vector3i(p_i, p_next, s_next));
    }

    // Converter para matrizes do Eigen
    Eigen::MatrixXd vertices(vertices_list.size(), 3);
    for (size_t i = 0; i < vertices_list.size(); ++i) {
        vertices.row(i) = vertices_list[i];
    }

    Eigen::MatrixXi faces(faces_list.size(), 3);
    for (size_t i = 0; i < faces_list.size(); ++i) {
        faces.row(i) = faces_list[i];
    }

    naval::core::Hull hull;
    hull.set_geometry(vertices, faces);
    return hull;
}

} // namespace naval::geometry
