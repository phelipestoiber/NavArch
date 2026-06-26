#pragma once
#include <Eigen/Dense>
#include <vector>
#include <string>
#include <memory>

namespace naval::core {

class Hull {
public:
    Hull() = default;
    ~Hull() = default;

    // Carrega geometria a partir de arquivos (será implementado na Fase 1)
    bool load_from_stl(const std::string& filepath);

    // Getters para a malha
    const Eigen::MatrixXd& get_vertices() const { return vertices_; }
    const Eigen::MatrixXi& get_faces() const { return faces_; }

    void set_geometry(const Eigen::MatrixXd& vertices, const Eigen::MatrixXi& faces) {
        vertices_ = vertices;
        faces_ = faces;
    }

private:
    Eigen::MatrixXd vertices_; // Nx3 matriz de vértices
    Eigen::MatrixXi faces_;    // Mx3 matriz de triângulos
};

class Tank {
public:
    Tank(const std::string& name, double volume, double permeability = 0.95)
        : name_(name), volume_(volume), permeability_(permeability) {}
    
    std::string get_name() const { return name_; }
    double get_volume() const { return volume_; }
    double get_permeability() const { return permeability_; }

private:
    std::string name_;
    double volume_;
    double permeability_;
};

} // namespace naval::core
