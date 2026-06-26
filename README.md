# NavArch — Ecossistema de Engenharia Naval

Este repositório contém a implementação do **Ecossistema de Engenharia Naval**, desenvolvido como o artefato principal de uma tese de doutorado em Engenharia Naval. O sistema é baseado em um núcleo numérico de alta performance em **C++20** com uma camada de orquestração, visualização e relatórios em **Python** (bindings via **pybind11**).

---

## Estrutura do Repositório

- `include/naval/` — Interfaces públicas do kernel em C++ (headers)
- `src/` — Implementação dos kernels C++ por módulo
- `bindings/` — Exposição dos kernels C++ para Python usando `pybind11`
- `python/naval/` — Código Python de relatórios, interface e CLI
- `tests/` — Testes unitários (GoogleTest) e de integração
- `Docs/` — Documentos de planejamento e progresso

---

## Como Compilar e Executar

### Pré-requisitos

1. **Compilador C++20** (GCC 12+, Clang 15+, ou MSVC)
2. **CMake 3.20+**
3. **Python 3.11+**
4. **Conan 2** (para gerenciamento de dependências C++)
5. **Poetry** (para gerenciamento de dependências Python)

### Passo 1: Instalar Dependências C++ via Conan

```bash
conan install . --build=missing -s build_type=Release -s compiler.cppstd=20
```

### Passo 2: Configurar e Compilar o Projeto

```bash
cmake --preset conan-release -DCMAKE_BUILD_TYPE=Release
cmake --build --preset conan-release
```

### Passo 3: Executar os Testes Unitários

```bash
ctest --preset conan-release
```

---

## Dashboard de Progresso

| Módulo | Versão Atual | Status | Validado contra |
|--------|--------------|--------|------------------|
| **01 — Fundação & Ambiente** | `v0.01.05` | Em progresso | — |
| **02 — Geometria 3D** | — | Não iniciado | Soluções analíticas |
| **03 — Hidrostática** | — | Não iniciado | Maxsurf |
| **04 — Core (Domínio)** | `v0.04.01` | Em progresso | — |
| **05 — Estabilidade Intacta** | — | Não iniciado | Maxsurf/Hydromax |
| **06 — Regulatório IMO** | — | Não iniciado | IS Code 2008 |
| ... | | | |

*Consulte [Docs/naval_ecosystem_versioning.md](Docs/naval_ecosystem_versioning.md) para o detalhamento completo.*
