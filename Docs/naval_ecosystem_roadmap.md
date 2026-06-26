# Ecossistema de Engenharia Naval em Python
## Roteiro de Estudo, Arquitetura e Ordem de Implementação

---

# PARTE 1 — ROTEIRO DE ESTUDO

## Fundamentos de Engenharia de Software

Estes são os pilares que transformam quem "escreve scripts" em quem **projeta sistemas**. A ordem abaixo é progressiva: cada item suporta os seguintes.

---

### 1. Algoritmos e Estruturas de Dados

**Por quê para este projeto:**
Uma malha não-estruturada de casco é um grafo. Um solver implícito depende de matrizes esparsas. Em C++, o controle explícito sobre layout de memória torna esse conhecimento ainda mais crítico — uma escolha errada de estrutura pode destruir a localidade de cache e degradar performance em 10×.

**O que dominar:**

- Listas, pilhas, filas e deques — e seus equivalentes STL (`std::vector`, `std::deque`, `std::queue`)
- Tabelas hash (`std::unordered_map`), conjuntos (`std::unordered_set`)
- Árvores e grafos — essenciais para malhas e conectividade; implementar com listas de adjacência em `std::vector`
- Complexidade de tempo/espaço (Big O)
- Localidade de cache: diferença entre AoS (Array of Structures) e SoA (Structure of Arrays) em C++ com Eigen

**Recursos:**
- Livro: *Grokking Algorithms* (Bhargava) — conceitos; depois *The Algorithm Design Manual* (Skiena)
- Prática: Project Euler e Advent of Code implementados em C++

---

### 2. Paradigmas de Programação

**Por quê para este projeto:**
Um solver pode ser procedural (passo a passo), usar orientação a objetos (elemento finito como classe) ou se beneficiar do funcional (transformações imutáveis de campos). Conhecer os estilos é essencial para ler e contribuir em bases como OpenFOAM.

**O que dominar:**

| Paradigma | Aplicação no projeto |
|-----------|----------------------|
| **Procedural** | Base para tudo; funções, escopo, efeitos colaterais |
| **Orientação a Objetos (OO)** | Modelar `Ship`, `Hull`, `Tank`, `Compartment` |
| **Funcional** | Critérios regulatórios, pipelines de dados, kernels paralelizáveis |
| **Data-Oriented Design (DoD)** | Kernels numéricos de hidrostática, estabilidade, CFD |

**Exercício prático:**
Reescreva uma função de cálculo de área de seção transversal primeiro de forma procedural, depois como método de classe, depois como função pura. Perceba as diferenças em testabilidade e acoplamento.

---

### 3. Modularização e Organização de Código

**Por quê para este projeto:**
O ecossistema naval terá 15+ módulos em C++. Em C++, a separação de responsabilidades é ainda mais crítica porque erros de linkagem e inclusão circular de headers são difíceis de desfazer depois.

**O que praticar:**

- Separação header (`.hpp`) e implementação (`.cpp`) — interface pública vs privada
- Namespaces para isolar módulos: `naval::hydrostatics`, `naval::stability`
- Organização de `CMakeLists.txt` por módulo — cada módulo é uma `STATIC_LIBRARY` ou `SHARED_LIBRARY`
- Gerenciamento de dependências com **Conan 2** ou **vcpkg**
- Separação de responsabilidades: leitura de dados, cálculo, saída
- Exposição seletiva via **pybind11**: apenas a API pública chega ao Python

**Regra de ouro:** se um módulo de hidrostática precisa incluir um header do módulo de relatórios, a arquitetura está errada.

---

### 4. Testes Automatizados

**Por quê para este projeto:**
Um erro de sinal em um fluxo convectivo ou uma condição de contorno trocada pode invalidar semanas de trabalho. Testes são sua linha de defesa.

**O que aprender (em ordem):**

1. **Testes unitários** com `pytest` — testar funções isoladas (ex.: cálculo de empuxo para um dado volume)
2. **Fixtures e mocks** — simular partes que não queremos executar (arquivo de malha, banco de dados)
3. **Testes de integração** — verificar que leitura de STL + kernel hidrostático produz resultado esperado
4. **TDD (Test-Driven Development)** — escrever o teste antes do código; útil ao implementar critérios IMO
5. **Cobertura de código** com `coverage.py`

**Recurso:** *Modern C++ Programming with Test-Driven Development* (Jeff Langr)

**Exemplo de TDD para critério IMO em GoogleTest:**
```cpp
// test_imo_criteria.cpp — escreva ANTES de implementar a função
#include <gtest/gtest.h>
#include "naval/regulatory/imo_intact.hpp"

TEST(IMOCriteria, AreaUnderGZ_0_30_Passes) {
    Eigen::VectorXd gz     = (Eigen::VectorXd(5) << 0.0, 0.10, 0.18, 0.22, 0.20).finished();
    Eigen::VectorXd angles = (Eigen::VectorXd(5) << 0.0, 10.0, 20.0, 30.0, 40.0).finished();
    auto [passed, msg] = naval::regulatory::criterion_area_0_30(gz, angles);
    EXPECT_TRUE(passed);
    EXPECT_THAT(msg, ::testing::HasSubstr("m·rad"));
}
```

---

### 5. Controle de Versão com Git

**Por quê para este projeto:**
Cada revisão do modelo do navio, cada mudança em critério regulatório, cada refatoração de kernel precisa de rastreabilidade — como revisões de projeto em engenharia.

**O que dominar:**

- Commits atômicos com mensagens significativas
- Branches para novas funcionalidades sem quebrar o principal
- Merge, rebase e resolução de conflitos
- GitHub/GitLab: issues, pull requests, code review
- **Git LFS** para arquivos grandes (malhas STL, resultados de simulação)

**Fluxo sugerido para o projeto:**
```
main          → versão estável do ecossistema
develop       → integração de módulos
feature/hydrostatics  → desenvolvimento de novo módulo
feature/stability     → em paralelo, sem conflito
```

---

### 6. Depuração, Logging e Profiling

**Por quê para este projeto:**
Um solver que roda por horas não pode depender de `printf()`. Em C++, bugs de memória são silenciosos — o programa pode retornar um número errado sem crashar. Você precisa de ferramentas ativas para encontrá-los.

**Ferramentas:**

- Depurador: **GDB** ou **LLDB**; integração visual no VS Code com `CodeLLDB`
- **Sanitizers** em tempo de compilação: `-fsanitize=address,undefined` — detectam buffer overflow, use-after-free, comportamento indefinido
- **Logging** com **spdlog** (header-only, rápido) em níveis `debug`, `info`, `warn`, `error`
- **Profiling**: `perf` (Linux), `Instruments` (macOS), ou **Valgrind/Callgrind** para análise de cache
- `assert()` e contratos (`[[expects]]` em C++23) para invariantes

**Exemplo de logging com spdlog:**
```cpp
#include <spdlog/spdlog.h>

HydrostaticResult compute_displacement(const Hull& hull, double draft) {
    spdlog::debug("Calculando deslocamento para calado {:.2f} m", draft);
    // ...
    spdlog::info("Deslocamento calculado: {:.1f} t", result.displacement);
    return result;
}
```

---

### 7. Gerenciamento de Memória e Otimização

**Por quê para este projeto:**
Em C++ você gerencia memória explicitamente — isso é poder e responsabilidade. Em kernels numéricos de hidrostática ou CFD, o layout de memória determina se você usa 10% ou 80% da banda de cache da CPU.

**Conceitos:**

- Stack vs heap; **RAII** — nunca `new`/`delete` manual; use `std::unique_ptr` e `std::shared_ptr`
- **Eigen** para vetores e matrizes: arrays contíguos, alinhados para SIMD
- SoA vs AoS: seções do casco como `Eigen::MatrixXd` (SoA) em vez de `std::vector<Section>` (AoS)
- Move semantics — evitar cópias de matrizes grandes com `std::move`
- `std::span` para referências não-proprietárias a arrays — sem cópia, sem alocação
- Profiling de cache com **perf stat** e **Cachegrind**

**Exercício prático:** implemente integração trapezoidal de áreas de seção em três versões: loop C++ puro, loop com Eigen vetorizado, e com flag `-O3 -march=native`. Meça com `std::chrono` e compare assembly gerado com `godbolt.org`.

---

### 8. Ambientes Isolados e Reprodutibilidade

**Por quê para este projeto:**
Colaboradores precisam compilar com exatamente as mesmas versões de Eigen, CGAL e spdlog. Em C++, diferenças de versão de biblioteca podem mudar resultados numéricos silenciosamente.

**Ferramentas:**

- **Conan 2** ou **vcpkg** — gerenciamento de dependências C++ com lock de versão
- **CMakePresets.json** — configurações de build reproduzíveis (Debug, Release, Sanitizers)
- **Docker** — imagem com compilador, bibliotecas e dados de exemplo; garante que qualquer colaborador compila igual
- **CPM.cmake** — alternativa leve para dependências via CMake puro

---

### 9. Padrões de Projeto (quando a base estiver sólida)

**Por quê para este projeto:**
Quando o ecossistema crescer, você precisará de soluções para problemas recorrentes como "trocar o método de resistência sem mexer em todo o código".

**Os mais úteis aqui:**

| Padrão | Aplicação no projeto |
|--------|----------------------|
| **Strategy** | Trocar Holtrop por Hollenbach sem alterar `Ship.resistance()` |
| **Factory** | Criar `Hull` de STL, OBJ ou parâmetros com a mesma interface |
| **Observer** | Atualizar gráficos enquanto otimização roda |
| **Decorator** | Adicionar logging ou timing a qualquer kernel |

---

## Recursos de Engenharia Naval

- *Principles of Naval Architecture* — SNAME (a bíblia)
- *Ship Stability for Masters and Mates* — Barrass & Derrett
- *Introduction to Naval Architecture* — Tupper
- IMO IS Code 2008 (estabilidade intacta) — disponível online
- SOLAS, MARPOL, ICLL 66 — textos regulatórios de referência
- Publicações ITTC para métodos de resistência e propulsão

---

# PARTE 2 — ARQUITETURA DA BIBLIOTECA

## Estrutura de Diretórios

```
naval_ecosystem/
│
├── CMakeLists.txt               # Build raiz — agrega todos os módulos
├── conanfile.py                 # Dependências: Eigen, CGAL, spdlog, GTest, pybind11
│
├── include/naval/               # Headers públicos (interface da biblioteca)
│   ├── core/
│   │   ├── vessel.hpp           # Classe Ship
│   │   ├── components.hpp       # Hull, Compartment, Tank, Appendage
│   │   └── loading.hpp          # LoadingCondition, WeightItem
│   ├── hydrostatics/
│   │   └── kernels.hpp
│   ├── stability/
│   │   ├── intact.hpp
│   │   └── damage.hpp
│   └── ...                      # (um header por módulo)
│
├── src/                         # Implementações (.cpp)
│   ├── core/
│   │   ├── CMakeLists.txt
│   │   ├── vessel.cpp
│   │   └── components.cpp
│   ├── geometry/
│   │   ├── CMakeLists.txt
│   │   ├── io.cpp               # Leitura/escrita STL, OBJ, IGES, STEP
│   │   ├── mesh_ops.cpp         # Fatiamento, volume, área, centroide (Eigen + CGAL)
│   │   └── parametric.cpp       # Cascos paramétricos: Wigley, Series 60
│   ├── hydrostatics/
│   │   ├── CMakeLists.txt
│   │   ├── kernels.cpp          # displacement, LCB, KB, BM, área WL — Eigen
│   │   └── curves.cpp           # Tabelas hidrostáticas
│   ├── stability/
│   │   ├── CMakeLists.txt
│   │   ├── intact.cpp           # Curvas KN, GZ
│   │   ├── damage.cpp           # Estabilidade avariada
│   │   └── tonnage.cpp          # Arqueação ITC 69
│   ├── load_line/
│   │   └── icll.cpp             # Bordo livre — ICLL 66
│   ├── hydrodynamics/
│   │   ├── resistance/
│   │   │   ├── holtrop.cpp
│   │   │   ├── hollenbach.cpp
│   │   │   └── savitsky.cpp
│   │   ├── seakeeping/
│   │   │   ├── strip_theory.cpp
│   │   │   └── raos.cpp
│   │   ├── maneuvering/
│   │   │   ├── derivatives.cpp
│   │   │   └── simulation.cpp
│   │   └── propulsion/
│   │       ├── b_series.cpp
│   │       ├── ka_series.cpp
│   │       └── cavitation.cpp
│   ├── structures/
│   │   ├── sections.cpp         # Propriedades de seção (Eigen)
│   │   ├── loads.cpp            # Cortante, momento fletor
│   │   └── fem.cpp              # Interface para deal.II / CalculiX
│   ├── systems/
│   │   ├── electrical.cpp
│   │   ├── piping.cpp
│   │   └── hvac.cpp
│   ├── load_management/
│   │   ├── conditions.cpp
│   │   └── loading_calc.cpp
│   ├── regulatory/
│   │   ├── criteria/
│   │   │   ├── imo_intact.cpp
│   │   │   ├── imo_damage.cpp
│   │   │   └── load_line.cpp
│   │   └── checker.cpp
│   ├── optimization/
│   │   ├── problems.cpp         # Funções objetivo e restrições
│   │   └── algorithms.cpp       # Wrappers: NLopt, Pagmo2
│   └── database/
│       ├── models.cpp           # Serialização HDF5 + JSON
│       └── repository.cpp       # save/load projetos
│
├── bindings/                    # Python bindings via pybind11
│   ├── CMakeLists.txt
│   ├── py_naval.cpp             # Módulo raiz
│   ├── py_hydrostatics.cpp
│   ├── py_stability.cpp
│   └── ...
│
├── python/                      # Camada Python pura (visualização, relatórios, CLI)
│   ├── naval/
│   │   ├── __init__.py
│   │   ├── visualization/
│   │   │   ├── plots2d.py       # matplotlib / plotly
│   │   │   └── plots3d.py       # pyvista (wrapper VTK)
│   │   ├── reports/
│   │   │   ├── templates/       # Jinja2 + LaTeX
│   │   │   └── generator.py
│   │   └── cli.py               # Interface typer
│
└── tests/
    ├── unit/
    │   ├── test_hydrostatics_kernels.cpp   # GoogleTest
    │   ├── test_stability_intact.cpp
    │   ├── test_holtrop.cpp
    │   └── test_regulatory_criteria.cpp
    ├── integration/
    │   ├── test_stl_to_hydrostatics.cpp
    │   └── test_full_stability_workflow.cpp
    └── fixtures/
        ├── wigley_hull.stl
        └── sample_loading.json
```


---

## Paradigmas por Módulo

| Módulo | Paradigma dominante | Justificativa |
|--------|---------------------|---------------|
| `core` | OO | Agregação e orquestração; o "navio" como entidade |
| `geometry` | DoD (funções sobre arrays) | Operações geométricas puras, alta performance |
| `hydrostatics` | DoD (NumPy kernels) | Integrações numéricas massivas sobre seções |
| `stability` | DoD + OO | Cálculo de GZ é vetorial; condição de carregamento é OO |
| `load_line` | Funcional + OO | Regras são funções puras; entrada é o casco (OO) |
| `hydrodynamics` | DoD / Funcional | Fórmulas empíricas e simulações numéricas |
| `structures` | DoD | Integração ao longo do comprimento, matrizes |
| `systems` | OO | Redes de componentes com estado |
| `load_management` | OO | Estado mutável; múltiplas condições editáveis |
| `regulatory` | Funcional puro | Cada critério é uma função `(dados) → (bool, msg)` |
| `optimization` | Funcional + OO | Funções objetivo e restrições; wrappers de algoritmos |
| `visualization` | Funcional | Recebe dados, retorna figuras — sem estado |
| `reports` | Template + Funcional | Preenchimento de dados em templates |
| `database` | OO (ORM) | Mapeamento objeto-relacional |

---

## Fluxo de Chamadas entre Módulos

O diagrama abaixo ilustra como os módulos se comunicam. A seta representa "chama" ou "usa dados de":

```
main.py / CLI / GUI
        │
        ▼
   core.vessel.Ship          ← ponto de entrada do usuário
        │
        ├──► geometry.io            (lê STL/OBJ → trimesh)
        │         │
        │         ▼
        │    geometry.mesh_ops      (corte, volume, centroide → arrays)
        │
        ├──► hydrostatics.curves    (tabela hidrostática)
        │         │
        │         ▼
        │    hydrostatics.kernels   (DoD puro — displacement, LCB, KB)
        │
        ├──► stability.intact       (curvas GZ)
        │         │
        │         ├── hydrostatics.kernels
        │         └── regulatory.criteria.imo_intact
        │
        ├──► hydrodynamics.resistance.holtrop   (R_total)
        │         │
        │         └── hydrodynamics.propulsion   (hélice, potência)
        │
        ├──► structures.loads       (cortante, momento fletor)
        │
        ├──► load_management        (condições de carregamento)
        │
        ├──► regulatory.checker     (conformidade IMO/SOLAS)
        │         │
        │         └── regulatory.criteria.*     (funções puras)
        │
        ├──► visualization          (gráficos 2D e 3D)
        │
        ├──► reports.generator      (PDF)
        │
        └──► database.repository    (salvar/carregar projeto)
```

---

## Exemplo de Implementação — Fluxo Hidrostático Completo

### Arquivo: `geometry/io.py`
Funções puras — lê arquivo e devolve arrays brutos.

```python
import trimesh
import numpy as np

def load_mesh(filepath: str):
    """Lê STL/OBJ e retorna (vertices, faces) em arrays NumPy."""
    mesh = trimesh.load(filepath)
    return np.array(mesh.vertices, dtype=np.float64), np.array(mesh.faces, dtype=np.int32)
```

### Arquivo: `core/components.py`
Classe Hull — encapsula geometria, expõe interface para cálculos.

```python
from geometry.io import load_mesh
from geometry import mesh_ops

class Hull:
    def __init__(self, mesh_file: str):
        self.vertices, self.faces = load_mesh(mesh_file)

    void get_sections(double draft, double trim_deg,
                      Eigen::VectorXd& x_out,
                      Eigen::VectorXd& areas_out,
                      Eigen::VectorXd& cy_out,
                      Eigen::VectorXd& cz_out) const;
};
```

### Arquivo: `src/hydrostatics/kernels.cpp`
Coração DoD — zero conhecimento sobre classes. Usa Eigen para todas as operações.

```cpp
// include/naval/hydrostatics/kernels.hpp
#pragma once
#include <Eigen/Dense>

namespace naval::hydrostatics {

struct DisplacementResult {
    double displacement_t;  // toneladas
    double lcb;             // metros
    double kb;              // metros
};

DisplacementResult compute_displacement(
    const Eigen::VectorXd& x,
    const Eigen::VectorXd& areas,
    const Eigen::VectorXd& cents_z,
    double rho = 1025.0);

} // namespace naval::hydrostatics
```

```cpp
// src/hydrostatics/kernels.cpp
#include "naval/hydrostatics/kernels.hpp"

namespace naval::hydrostatics {

// Integração trapezoidal com Eigen — sem loops Python, sem GIL
static double trapz(const Eigen::VectorXd& y, const Eigen::VectorXd& x) {
    return 0.5 * ((y.head(y.size()-1) + y.tail(y.size()-1)).array()
                * (x.tail(x.size()-1) - x.head(x.size()-1)).array()).sum();
}

DisplacementResult compute_displacement(
    const Eigen::VectorXd& x,
    const Eigen::VectorXd& areas,
    const Eigen::VectorXd& cents_z,
    double rho)
{
    double volume = trapz(areas, x);
    double lcb    = (volume > 0) ? trapz((areas.array() * x.array()).matrix(), x) / volume : 0.0;
    double kb     = (volume > 0) ? trapz((areas.array() * cents_z.array()).matrix(), x) / volume : 0.0;
    return { volume * rho / 1000.0, lcb, kb };
}

} // namespace naval::hydrostatics
```

### Arquivo: `src/hydrostatics/curves.cpp`
Orquestração — faz a ponte entre Hull e kernels.

```cpp
#include "naval/hydrostatics/curves.hpp"
#include "naval/hydrostatics/kernels.hpp"

namespace naval::hydrostatics {

HydrostaticTable generate_table(const naval::core::Hull& hull,
                                const Eigen::VectorXd& drafts) {
    HydrostaticTable table;
    table.reserve(drafts.size());
    for (int i = 0; i < drafts.size(); ++i) {
        Eigen::VectorXd x, areas, cy, cz;
        hull.get_sections(drafts[i], 0.0, x, areas, cy, cz);
        auto result = compute_displacement(x, areas, cz);
        table.push_back({ drafts[i], result.displacement_t, result.lcb, result.kb });
    }
    return table;
}

} // namespace naval::hydrostatics
```

### Arquivo: `src/core/vessel.cpp`
Ship — interface de alto nível para o usuário em C++.

```cpp
#include "naval/core/vessel.hpp"
#include "naval/hydrostatics/curves.hpp"

namespace naval::core {

HydrostaticTable Ship::hydrostatic_table(const Eigen::VectorXd& drafts) const {
    return naval::hydrostatics::generate_table(*hull_, drafts);
}

} // namespace naval::core
```

### Arquivo: `bindings/py_hydrostatics.cpp`
Exposição via pybind11 — o engenheiro usa Python, o motor roda em C++.

```cpp
#include <pybind11/pybind11.h>
#include <pybind11/eigen.h>
#include "naval/hydrostatics/kernels.hpp"

namespace py = pybind11;

PYBIND11_MODULE(_naval_hydrostatics, m) {
    py::class_<naval::hydrostatics::DisplacementResult>(m, "DisplacementResult")
        .def_readonly("displacement_t", &naval::hydrostatics::DisplacementResult::displacement_t)
        .def_readonly("lcb",            &naval::hydrostatics::DisplacementResult::lcb)
        .def_readonly("kb",             &naval::hydrostatics::DisplacementResult::kb);

    m.def("compute_displacement", &naval::hydrostatics::compute_displacement,
          py::arg("x"), py::arg("areas"), py::arg("cents_z"), py::arg("rho") = 1025.0);
}
```

### Arquivo: `python/naval/main_example.py`
O engenheiro escreve Python — o desempenho é C++.

```python
import numpy as np
from naval import Ship  # wrapper pybind11

navio = Ship("MV Exemplo")
navio.load_hull("casco.stl")

calados = np.linspace(1.0, 10.0, 37)
tabela  = navio.hydrostatic_table(calados)

# tabela é um list[HydrostaticRow] exposto via pybind11
for row in tabela:
    print(f"T={row.draft:.2f}m  Δ={row.displacement_t:.1f}t  LCB={row.lcb:.3f}m")
```

---

## Linguagem Principal: C++ (padrão C++20)

A biblioteca central será escrita em C++20, com bindings Python via **pybind11** para uso interativo, scripts e relatórios. Essa combinação entrega performance máxima nos kernels numéricos e mantém Python como camada de orquestração e visualização.

```
C++ (núcleo)  ──pybind11──►  Python (interface, relatórios, visualização)
```

### Toolchain C++

| Finalidade | Ferramenta |
|------------|-----------|
| Build system | CMake 3.20+ |
| Gerenciador de pacotes | Conan 2 ou vcpkg |
| Compilador | GCC 12+ ou Clang 15+ |
| Testes | GoogleTest + GoogleMock |
| Cobertura de código | gcov + lcov |
| Análise estática | clang-tidy, cppcheck |
| Formatação | clang-format |
| Documentação | Doxygen + Sphinx (via Breathe) |
| Profiling | Valgrind, perf, gprof |
| Sanitizers | AddressSanitizer, UBSanitizer |
| CI/CD | GitHub Actions com matrix de compiladores |

### Bibliotecas C++ por Domínio

| Finalidade | Biblioteca |
|------------|-----------|
| Álgebra linear densa | **Eigen 3** — padrão ouro para matrizes e vetores |
| Geometria computacional | **CGAL** — fatiamento de malhas, interseções, Delaunay |
| Leitura/escrita de malhas | **libMesh**, **OpenMesh**, ou parser próprio para STL/OBJ |
| Visualização 3D | **VTK** — exportação; **ParaView** para inspeção |
| Integração com CFD | **OpenFOAM** — interoperabilidade nativa (ambos C++) |
| Elementos finitos | **deal.II** — FEM de alto desempenho |
| Otimização | **NLopt**, **Pagmo2** |
| Persistência / serialização | **HDF5** (via libhdf5), **nlohmann/json** |
| Testes unitários | **GoogleTest (GTest)** |
| Python bindings | **pybind11** |
| Unidades físicas | **mp-units** (C++23) ou **Boost.Units** |

### Bibliotecas Python (camada de interface)

| Finalidade | Biblioteca |
|------------|-----------|
| Visualização 2D | `matplotlib`, `plotly` |
| Visualização 3D | `pyvista` (wrapper VTK) |
| Relatórios | `Jinja2` + LaTeX / `WeasyPrint` |
| Notebooks de validação | `jupyter` |
| CLI de alto nível | `typer` |

---

# PARTE 3 — ORDEM DE IMPLEMENTAÇÃO

## Filosofia

Cada fase entrega valor utilizável e serve de base para a próxima. Nunca implementar um módulo sem testes. Nunca pular a arquitetura por pressa.

---

## Fase 0 — Fundação (2–4 semanas)

**Objetivo:** ambiente profissional C++ configurado, sem nenhum cálculo naval ainda.

- [ ] Criar repositório Git com estrutura de diretórios completa
- [ ] Configurar `CMakeLists.txt` raiz e por módulo; `CMakePresets.json` (Debug, Release, Sanitizers)
- [ ] Configurar `Conan 2` com dependências base (Eigen, GoogleTest, spdlog, pybind11)
- [ ] Configurar `clang-format` e `clang-tidy` com pre-commit hooks
- [ ] Escrever `README.md` com visão do projeto e instruções de build
- [ ] CI com GitHub Actions: compilar em GCC e Clang, rodar testes, checar cobertura
- [ ] Criar casco de Wigley em C++ como fixture de testes (parâmetros → geometria analítica)

**Resultado:** `cmake --build && ctest` passa do zero em qualquer máquina Linux/macOS.

---

## Fase 1 — Geometria e Hidrostática (4–6 semanas)

**Objetivo:** dado um arquivo STL, calcular a tabela hidrostática completa.

- [ ] `geometry/io.py` — leitura de STL/OBJ com trimesh
- [ ] `geometry/mesh_ops.py` — fatiamento do casco em seções transversais
- [ ] `hydrostatics/kernels.py` — deslocamento, LCB, KB, BM, área de linha d'água
- [ ] `hydrostatics/curves.py` — geração da tabela para múltiplos calados e trims
- [ ] `core/components.py` — classe `Hull`
- [ ] `core/vessel.py` — classe `Ship` com método `hydrostatic_table()`
- [ ] Testes unitários para todos os kernels com valores analíticos conhecidos
- [ ] Teste de integração: Wigley STL → tabela → comparar com valores de referência

**Resultado:** `navio.hydrostatic_table(calados)` funciona e está validado.

---

## Fase 2 — Estabilidade Intacta e Regulatório Básico (4–6 semanas)

**Objetivo:** curva GZ completa e verificação de critérios IMO IS Code 2008.

- [ ] `stability/intact.py` — curvas KN (separadas do CG), braços GZ
- [ ] `regulatory/criteria/imo_intact.py` — funções puras para cada critério:
  - Área sob GZ de 0° a 30°  ≥ 0,055 m·rad
  - Área sob GZ de 0° a 40°  ≥ 0,090 m·rad
  - Área sob GZ de 30° a 40° ≥ 0,030 m·rad
  - GZ máximo ≥ 0,20 m com ângulo de ocorrência ≥ 25°
  - GM inicial ≥ 0,15 m
- [ ] `regulatory/checker.py` — aplica todos os critérios, gera dict de resultados
- [ ] Testes: cada critério testado com curva GZ que passa e outra que reprovada

**Resultado:** `navio.check_imo_criteria(condition)` retorna relatório de conformidade.

---

## Fase 3 — Gerenciamento de Carregamento (3–4 semanas)

**Objetivo:** definir condições de carregamento e calcular automaticamente estabilidade e trim.

- [ ] `core/loading.py` — `LoadingCondition`, `WeightItem`
- [ ] `core/components.py` — classe `Tank` com curvas de capacidade
- [ ] `load_management/conditions.py` — condições padrão (plena carga, lastro, meia carga)
- [ ] `load_management/loading_calc.py` — distribuição de pesos, trim de equilíbrio, CG composto
- [ ] Integração com `stability/intact.py` — estabilidade por condição

**Resultado:** engenheiro define tanques e pesos; sistema calcula trim e GZ automaticamente.

---

## Fase 4 — Visualização e Relatórios (3–4 semanas)

**Objetivo:** saídas profissionais para as análises já implementadas.

- [ ] `visualization/plots2d.py` — curva GZ, hidrostáticas, tabela de estabilidade
- [ ] `visualization/plots3d.py` — casco 3D com linha d'água, compartimentos coloridos
- [ ] `reports/templates/` — templates LaTeX para relatório de estabilidade e prova de inclinação
- [ ] `reports/generator.py` — preenche templates com dados e exporta PDF

**Resultado:** relatório completo de estabilidade gerado automaticamente.

---

## Fase 5 — Estabilidade Avariada e Arqueação (4–6 semanas)

**Objetivo:** conformidade com requisitos SOLAS e arqueação ITC 69.

- [ ] `core/components.py` — `Compartment` com permeabilidade e posição
- [ ] `stability/damage.py` — algoritmos *lost buoyancy* e *added weight*
- [ ] `regulatory/criteria/imo_damage.py` — critérios SOLAS de estabilidade residual
- [ ] `stability/tonnage.py` — arqueação bruta e líquida (ITC 69)
- [ ] `load_line/icll.py` — bordo livre mínimo (ICLL 66)

**Resultado:** análise completa de avaria e emissão de arqueação calculável.

---

## Fase 6 — Resistência ao Avanço e Propulsão (4–6 semanas)

**Objetivo:** dado o casco e a velocidade de serviço, calcular potência propulsora.

- [ ] `hydrodynamics/resistance/holtrop.py` — método Holtrop-Mennen completo
- [ ] `hydrodynamics/resistance/hollenbach.py` — método alternativo
- [ ] `hydrodynamics/resistance/base.py` — interface Strategy para troca de método
- [ ] `hydrodynamics/propulsion/b_series.py` — séries B de Wageningen
- [ ] Integração: `navio.resistance(speed)` → `navio.design_propeller()`
- [ ] Validação com casos de referência publicados (ITTC)

**Resultado:** previsão de potência e especificação preliminar do propulsor.

---

## Fase 7 — Estrutura (4–6 semanas)

**Objetivo:** distribuição de esforços ao longo do navio em água tranquila e ondas.

- [ ] `structures/sections.py` — propriedades de seção mestra (área, inércia, módulo)
- [ ] `structures/loads.py` — distribuição de peso/empuxo, força cortante, momento fletor
- [ ] Verificação de módulo mínimo de seção conforme regras de classificadora
- [ ] `structures/fem.py` — interface para CalculiX ou Code_Aster (análise avançada)

**Resultado:** diagrama de esforços em qualquer condição de carregamento.

---

## Fase 8 — Sistemas Auxiliares (3–4 semanas)

**Objetivo:** balanço elétrico e dimensionamento de sistemas de tubulação.

- [ ] `systems/electrical.py` — balanço elétrico por modo de operação (mar, porto, manobra)
- [ ] `systems/piping.py` — perda de carga Darcy-Weisbach, seleção de bombas
- [ ] `systems/hvac.py` — carga térmica, dimensionamento de dutos

**Resultado:** verificação de capacidade de geradores e bombas para cada condição.

---

## Fase 9 — Seakeeping e Manobrabilidade (6–8 semanas)

**Objetivo:** comportamento do navio em ondas e em manobras.

- [ ] `hydrodynamics/seakeeping/strip_theory.py` — método de fatias 2D
- [ ] `hydrodynamics/seakeeping/raos.py` — RAOs para 6 graus de liberdade
- [ ] `hydrodynamics/maneuvering/derivatives.py` — derivadas hidrodinâmicas
- [ ] `hydrodynamics/maneuvering/simulation.py` — simulação zig-zag e círculo de giro

**Resultado:** predição de movimentos em ondas e diâmetro de giro.

---

## Fase 10 — Banco de Dados e Persistência (2–3 semanas)

**Objetivo:** salvar e carregar projetos completos; histórico de análises.

- [ ] `database/models.py` — ORM com SQLAlchemy (SQLite para portabilidade)
- [ ] `database/repository.py` — `save(ship)`, `load(project_id)`, `list_projects()`
- [ ] Exportação para HDF5 para arrays grandes (malhas, séries temporais)
- [ ] Integração com Git para versionamento do modelo do navio

**Resultado:** projetos persistidos e rastreáveis.

---

## Fase 11 — Otimização (4–6 semanas)

**Objetivo:** otimização paramétrica de forma do casco para minimizar resistência.

- [ ] `geometry/parametric.py` — cascos paramétricos com variáveis controláveis (L, B, T, Cb)
- [ ] `optimization/problems.py` — definição de variáveis, objetivos e restrições
- [ ] `optimization/algorithms.py` — wrappers para `scipy.optimize` e `pygmo`
- [ ] Problema exemplo: minimizar resistência ao avanço mantendo deslocamento e GM fixos

**Resultado:** otimização automática de forma do casco com restrições de estabilidade.

---

## Cronograma Estimado

| Fase | Conteúdo | Duração estimada |
|------|----------|-----------------|
| 0 | Fundação e ambiente | 2–4 semanas |
| 1 | Geometria e Hidrostática | 4–6 semanas |
| 2 | Estabilidade intacta e regulatório | 4–6 semanas |
| 3 | Gerenciamento de carregamento | 3–4 semanas |
| 4 | Visualização e relatórios | 3–4 semanas |
| 5 | Estabilidade avariada e arqueação | 4–6 semanas |
| 6 | Resistência e propulsão | 4–6 semanas |
| 7 | Estruturas | 4–6 semanas |
| 8 | Sistemas auxiliares | 3–4 semanas |
| 9 | Seakeeping e manobrabilidade | 6–8 semanas |
| 10 | Banco de dados | 2–3 semanas |
| 11 | Otimização | 4–6 semanas |
| **Total** | | **~12–18 meses** |

---

## Critérios de Conclusão de Cada Fase

Antes de avançar para a próxima fase, verifique:

- [ ] Cobertura de testes ≥ 80% nos módulos da fase
- [ ] Todos os testes passando no CI (GitHub Actions)
- [ ] Docstrings em todas as funções públicas
- [ ] Pelo menos um caso de validação com dado de referência publicado
- [ ] README do módulo atualizado

---

*Documento gerado com base em arquitetura de ecossistema de engenharia naval em Python — orientado a múltiplos paradigmas (OO, DoD, Funcional).*
