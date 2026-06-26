#include "naval/core/components.hpp"
#include <spdlog/spdlog.h>

namespace naval::core {

bool Hull::load_from_stl(const std::string& filepath) {
    spdlog::warn("load_from_stl nao implementado ainda (planejado para a Fase 1). Arquivo: {}", filepath);
    return false;
}

} // namespace naval::core
