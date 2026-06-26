# Ecossistema de Engenharia Naval — Plano de Doutorado
## Subdivisão em 4 Anos

---

## Visão Geral

Um doutorado não é apenas um projeto de software — é uma **contribuição original ao conhecimento**. O ecossistema é o artefato, mas a tese é a argumentação de por que ele é relevante, como foi validado e o que ele revela que não era sabido antes.

A subdivisão abaixo equilibra três frentes simultâneas ao longo dos 4 anos:

- **Desenvolvimento** — implementação progressiva dos módulos
- **Estudo** — pilares de engenharia de software e aprofundamento técnico naval
- **Pesquisa** — revisão de literatura, validação, publicações e escrita da tese

```
ANO 1: Fundação sólida — ambiente, arquitetura, geometria, hidrostática
ANO 2: Núcleo naval — estabilidade, estrutura, carregamento, regulatório
ANO 3: Hidrodinâmica avançada — resistência, propulsão, seakeeping, sistemas
ANO 4: Integração e síntese — otimização, banco de dados, validação, tese
```

Cada ano termina com pelo menos **uma publicação** e um **marco acadêmico** claro.

---

## ANO 1 — Fundação, Geometria e Hidrostática

### Objetivo do ano
Construir a espinha dorsal do ecossistema: o ambiente de desenvolvimento profissional, o modelo de dados central (`Ship`, `Hull`, `Tank`) e os primeiros módulos funcionais — geometria e hidrostática — com validação rigorosa contra casos analíticos e software comercial.

Ao final do Ano 1 você deve ser capaz de dizer: *"dado um arquivo STL de um casco, o sistema calcula automaticamente a tabela hidrostática completa e valida contra o Maxsurf/Hydromax."*

---

### Trimestre 1 — Ambiente e Arquitetura (meses 1–3)

**Estudo de engenharia de software:**
- Algoritmos e estruturas de dados — listas, grafos, Big O
- Paradigmas: procedural, OO, funcional e DoD; quando usar cada um
- Git avançado: branches, CI/CD com GitHub Actions
- `pytest`, TDD, cobertura de código

**Desenvolvimento:**
- Estrutura completa de diretórios C++ do ecossistema
- Configuração de `CMake`, `Conan 2`, `clang-format`, `clang-tidy`, `pre-commit`
- CI no GitHub Actions: compilar em GCC e Clang, rodar GoogleTest, gerar relatório de cobertura (lcov)
- Casco de Wigley paramétrico em C++ como fixture de testes (volume e centroide com solução analítica)
- `README.md` com visão do projeto e instruções de build reproduzíveis

**Pesquisa:**
- Revisão de literatura: ferramentas existentes (Maxsurf, NAPA, DELFTship, GHS)
- Identificar lacunas: o que é proprietário, o que é fechado, o que não existe em open-source
- Definir a contribuição original da tese (ex.: *"primeiro ecossistema aberto, modular e validado para projeto naval integrado"*)
- Registro no orientador: proposta de pesquisa preliminar

**Marcos:**
- [ ] Repositório Git com CI: `cmake --build && ctest` passa em GCC e Clang
- [ ] Proposta de pesquisa preliminar entregue ao orientador
- [ ] Revisão de literatura: 30+ artigos fichados

---

### Trimestre 2 — Geometria 3D (meses 4–6)

**Estudo de engenharia de software:**
- Eigen 3 — operações vetoriais, matrizes esparsas, alinhamento SIMD
- CGAL — fatiamento de malhas poligonais, interseção de planos com superfícies trianguladas
- Sanitizers em tempo de compilação: AddressSanitizer, UBSanitizer; Valgrind/Callgrind para profiling de cache

**Desenvolvimento:**
- `src/geometry/io.cpp` — parser STL binário/ASCII e OBJ; exportação para VTK
- `src/geometry/mesh_ops.cpp` — fatiamento do casco com CGAL; cálculo de volume e centroide por integração numérica com Eigen
- `src/geometry/parametric.cpp` — geração de cascos paramétricos (Wigley, Series 60) para testes controlados
- `include/naval/core/components.hpp` + `src/core/components.cpp` — classes `Hull`, `Appendage`
- Testes GoogleTest com valores analíticos (paralelepípedo, semi-esfera — soluções exatas conhecidas)

**Pesquisa:**
- Revisão de métodos de integração numérica em malhas trianguladas (regra de Gauss, transformação de Green)
- Documentar decisões de implementação: por que SoA em vez de AoS, por que trimesh

**Marcos:**
- [ ] `geometry` completo e testado (cobertura ≥ 85%)
- [ ] Validação: volume de paralelepípedo STL difere < 0,1% do analítico

---

### Trimestre 3 — Hidrostática (meses 7–9)

**Estudo de engenharia de software:**
- GoogleTest avançado: fixtures `TEST_F`, GoogleMock para interfaces de IO
- `pybind11` — expor kernels C++ ao Python com `py::array_t<double>` e `pybind11/eigen.h`
- Doxygen + Breathe + Sphinx — documentação automática a partir de comentários C++

**Desenvolvimento:**
- `hydrostatics/kernels.py` — deslocamento, LCB, LCF, KB, BM, KM, área de linha d'água, coeficientes de forma (Cb, Cm, Cp, Cw)
- `hydrostatics/curves.py` — tabela hidrostática para múltiplos calados e trims
- `core/vessel.py` — classe `Ship` com método `hydrostatic_table()`
- `visualization/plots2d.py` — primeiros gráficos: curvas hidrostáticas

**Pesquisa:**
- Implementar pelo menos dois métodos de integração (Simpson e trapézio adaptativo) e comparar precisão vs desempenho
- Benchmark: comparar resultados com Maxsurf para 3 cascos distintos (navio de carga, barcaça, embarcação de alumínio)

**Marcos:**
- [ ] `hydrostatics` completo e testado
- [ ] Validação contra Maxsurf: deslocamento difere < 0,5% para todos os casos
- [ ] Gráfico de curvas hidrostáticas gerado automaticamente

---

### Trimestre 4 — Consolidação e Primeira Publicação (meses 10–12)

**Estudo de engenharia de software:**
- Docker: criar imagem reproduzível com todo o ambiente
- Ambientes isolados, `poetry.lock`
- Padrões de projeto: Factory (criação de `Hull`) e Strategy (métodos de integração)

**Desenvolvimento:**
- `python/naval/reports/templates/hydrostatics.html` — relatório hidrostático em HTML/PDF via Jinja2
- `python/naval/reports/generator.py` — geração automática a partir de dados exportados pelo C++ via pybind11
- Dockerizar o ambiente: imagem com GCC, Conan, dependências e exemplo reproduzível
- Documentação pública com `mkdocs` + Doxygen gerado automaticamente no CI

**Pesquisa:**
- Redigir artigo: *"An open-source modular framework for naval hydrostatic calculations: architecture, validation and benchmarking"*
- Submeter para congresso (ex.: SOBENA, PRADS, ou similar)

**Marcos:**
- [ ] Relatório hidrostático gerado em PDF automaticamente
- [ ] Docker com exemplo reproduzível
- [ ] Artigo submetido
- [ ] Apresentação do progresso ao orientador (revisão do Ano 1)

---

## ANO 2 — Estabilidade, Estrutura e Regulatório

### Objetivo do ano
Expandir o ecossistema para cobrir o núcleo regulatório e estrutural: estabilidade intacta e avariada, gerenciamento de carregamento, momento fletor e esforço cortante, e o módulo regulatório com critérios IMO/SOLAS. Ao final do Ano 2 o sistema deve ser capaz de gerar automaticamente um **booklet de estabilidade** em conformidade com a IMO.

---

### Trimestre 5 — Estabilidade Intacta (meses 13–15)

**Estudo de engenharia de software:**
- Refatoração segura com testes como rede de proteção
- Princípios SOLID aplicados ao modelo de domínio
- Integração contínua com relatórios de cobertura automáticos

**Desenvolvimento:**
- `stability/intact.py` — curvas KN (braços de endireitamento para CG na quilha), curvas GZ para um dado KG, ângulo de equilíbrio, GM dinâmico
- `core/loading.py` — `LoadingCondition`, `WeightItem`
- `load_management/conditions.py` — condições padrão: plena carga, saída de porto, chegada ao porto, lastro
- `load_management/loading_calc.py` — cálculo de CG composto, distribuição de pesos ao longo do navio

**Pesquisa:**
- Revisão de IS Code 2008 e interpretações circulares da IMO
- Revisão de métodos numéricos para curvas KN: método do plano inclinado vs integração direta

**Marcos:**
- [ ] Curva GZ calculada para qualquer condição de carregamento
- [ ] Validação contra Maxsurf/Hydromax para 3 cascos distintos

---

### Trimestre 6 — Módulo Regulatório e Relatórios Avançados (meses 16–18)

**Estudo de engenharia de software:**
- Programação funcional aplicada: funções puras e composição
- `pydantic` para validação de dados de entrada
- Geração de PDF com LaTeX via Python

**Desenvolvimento:**
- `regulatory/criteria/imo_intact.py` — todos os critérios do IS Code 2008:
  - Área 0°–30° ≥ 0,055 m·rad
  - Área 0°–40° ≥ 0,090 m·rad
  - Área 30°–40° ≥ 0,030 m·rad
  - GZ máximo ≥ 0,20 m com ângulo ≥ 25°
  - GM inicial ≥ 0,15 m
  - Ângulo de alagamento
- `regulatory/checker.py` — aplica todos os critérios, retorna dict `{critério: (passou, margem, msg)}`
- `reports/templates/stability.tex` — template LaTeX para booklet de estabilidade
- `stability/tonnage.py` — arqueação bruta e líquida (ITC 69)
- `load_line/icll.py` — bordo livre mínimo (ICLL 66)

**Pesquisa:**
- Documentar como cada critério regulatório foi traduzido em função testável
- Validação cruzada: resultados do sistema vs aprovação de projetos reais conhecidos

**Marcos:**
- [ ] Booklet de estabilidade gerado automaticamente em PDF
- [ ] 100% dos critérios do IS Code 2008 implementados e testados
- [ ] Arqueação e linha de carga calculáveis

---

### Trimestre 7 — Estabilidade Avariada (meses 19–21)

**Estudo de engenharia de software:**
- Algoritmos de busca e grafos (úteis para algoritmos de inundação progressiva)
- Otimização de memória para simulações de múltiplos cenários
- Paralelização com `concurrent.futures`

**Desenvolvimento:**
- `core/components.py` — `Compartment` com permeabilidade, grupo de inundação, conexões
- `stability/damage.py`:
  - Algoritmo *lost buoyancy* (capacidade perdida)
  - Algoritmo *added weight* (peso adicionado)
  - Inundação progressiva entre compartimentos
  - Cálculo de GZ avariado
- `regulatory/criteria/imo_damage.py` — critérios SOLAS Ch. II-1:
  - GZ residual ≥ 0,10 m
  - Ângulo de equilíbrio ≤ 15°
  - Área sob GZ de 0° a 20° ≥ 0,0175 m·rad (navios de carga)
- Testes: cenários de inundação com compartimentos conhecidos, comparar com GHS

**Pesquisa:**
- Revisão de métodos determinísticos vs probabilísticos de estabilidade avariada (SOLAS 2009 probabilístico)
- Identificar oportunidade de contribuição: implementação do método probabilístico em open-source

**Marcos:**
- [ ] Estabilidade avariada para qualquer combinação de compartimentos
- [ ] Validação contra GHS ou Maxsurf Stability

---

### Trimestre 8 — Estruturas e Segunda Publicação (meses 22–24)

**Estudo de engenharia de software:**
- Interfaces e protocolos Python (duck typing formal com `Protocol`)
- `numba` para aceleração de loops críticos
- Benchmarking sistemático com `pytest-benchmark`

**Desenvolvimento:**
- `structures/sections.py` — momento de inércia, módulo resistente, área efetiva de seção mestra
- `structures/loads.py` — distribuição integrada de peso e empuxo, força cortante e momento fletor em água tranquila
- Verificação de módulo mínimo de seção conforme regras de sociedade classificadora (DNV/BV simplificado)
- `visualization/plots2d.py` expandido — diagramas de esforços

**Pesquisa:**
- Redigir artigo: *"Integrated intact and damage stability assessment using an open-source naval architecture framework"*
- Submeter para periódico (ex.: Ocean Engineering, Ships and Offshore Structures)

**Marcos:**
- [ ] Diagrama de momento fletor e esforço cortante gerado automaticamente
- [ ] Artigo submetido a periódico
- [ ] Qualificação de doutorado (exame de qualificação) — apresentar Ano 1 + Ano 2

---

## ANO 3 — Hidrodinâmica, Propulsão e Sistemas

### Objetivo do ano
Adicionar as camadas de performance: resistência ao avanço por métodos empíricos e CFD, projeto de propulsor, seakeeping, manobrabilidade e sistemas auxiliares (elétrico, tubulação). Ao final do Ano 3 o sistema cobre o ciclo de desempenho completo de uma embarcação.

---

### Trimestre 9 — Resistência ao Avanço (meses 25–27)

**Estudo de engenharia de software:**
- Strategy pattern em C++ com classes base virtuais puras (`virtual double compute(...) = 0`)
- Integração com OpenFOAM via `subprocess` Python ou diretamente como biblioteca C++
- Validação estatística: erro médio e desvio padrão calculados com Eigen

**Desenvolvimento:**
- `include/naval/hydrodynamics/resistance/base.hpp` — classe abstrata `ResistanceMethod` (interface Strategy)
- `src/hydrodynamics/resistance/holtrop.cpp` — Holtrop-Mennen 1984 completo (forma, friccional, apêndices, ondas, ar)
- `src/hydrodynamics/resistance/hollenbach.cpp` — método Hollenbach (navios de carga modernos)
- `src/hydrodynamics/resistance/savitsky.cpp` — método Savitsky (embarcações de planeio)
- `ship.resistance(speed, method)` exposto via pybind11 com interface unificada
- Curvas de resistência total em função da velocidade

**Pesquisa:**
- Validação com dados de tanque de provas de referência (ITTC benchmark cases)
- Quantificar faixa de validade e erro esperado de cada método

**Marcos:**
- [ ] 3+ métodos de resistência implementados e intercambiáveis
- [ ] Validação com dados ITTC: erro médio < 5% para Holtrop em navios dentro do domínio

---

### Trimestre 10 — Propulsão e Seakeeping (meses 28–30)

**Estudo de engenharia de software:**
- Transformada de Fourier com **FFTW3** em C++ (padrão ouro para FFT em HPC)
- Integração de EDOs com **Boost.Numeric.Odeint** — essencial para simulações de manobra
- Serialização de séries temporais em HDF5 com `libhdf5`

**Desenvolvimento:**
- `src/hydrodynamics/propulsion/b_series.cpp` — séries B de Wageningen: KT, KQ, eficiência em função de J (Eigen para interpolação)
- `src/hydrodynamics/propulsion/ka_series.cpp` — séries Ka com duto (hélice em bocal)
- `src/hydrodynamics/propulsion/cavitation.cpp` — critério de Burrill
- `ship.design_propeller(resistance, rpm_range)` via pybind11 — retorna D, P/D, número de pás, eficiência
- `src/hydrodynamics/seakeeping/strip_theory.cpp` — teoria de fatias 2D (Salvesen-Tuck-Faltinsen) com FFTW3
- `src/hydrodynamics/seakeeping/raos.cpp` — RAOs para 6 DoF, espectros de resposta em mar irregular

**Pesquisa:**
- Revisão comparativa: teoria de fatias vs métodos de painel 3D (BEM)
- Documentar limitações de validade da teoria de fatias (Fn, geometria da popa)

**Marcos:**
- [ ] Propulsor projetado automaticamente a partir da resistência
- [ ] RAOs calculados e plotados para embarcação de referência
- [ ] Integração casco-motor-hélice com previsão de velocidade de serviço

---

### Trimestre 11 — Manobrabilidade e Sistemas Auxiliares (meses 31–33)

**Estudo de engenharia de software:**
- Simulação de sistemas dinâmicos com Boost.Numeric.Odeint (integrador Runge-Kutta)
- Modelagem de redes de tubulação como grafos com `boost::graph`
- `mp-units` (C++23) ou Boost.Units para gestão de unidades físicas em todo o ecossistema

**Desenvolvimento:**
- `src/hydrodynamics/maneuvering/derivatives.cpp` — derivadas hidrodinâmicas de manobra (Clarke ou banco de dados estatístico)
- `src/hydrodynamics/maneuvering/simulation.cpp` — simulação zig-zag 10°/10°, círculo de giro, manobra de parada (Boost.Odeint)
- `src/systems/electrical.cpp` — balanço elétrico por modo: mar, porto, manobra, emergência
- `src/systems/piping.cpp` — perda de carga Darcy-Weisbach, dimensionamento de bombas (curva de sistema vs curva de bomba)
- `src/systems/hvac.cpp` — carga térmica por compartimento, dimensionamento de dutos

**Pesquisa:**
- Validação da simulação de manobra contra dados de ensaio em modelo (se disponível) ou software comercial (Seaman)

**Marcos:**
- [ ] Diâmetro de giro e índices de zig-zag calculáveis
- [ ] Balanço elétrico completo gerado automaticamente
- [ ] Dimensionamento de bombas e redes de tubulação

---

### Trimestre 12 — Integração e Terceira Publicação (meses 34–36)

**Estudo de engenharia de software:**
- Integração de sistemas: como conectar 10+ módulos sem acoplamento
- API pública: design de interface para usuário final
- CLI com `typer`: interface de linha de comando profissional

**Desenvolvimento:**
- CLI completa: `naval hydrostatics`, `naval stability`, `naval resistance` como subcomandos
- Integração de todos os módulos do Ano 3 com `Ship`
- `load_management` expandido: integração com resistência e propulsão (velocidade por condição de carregamento)
- Testes de integração ponta a ponta: STL → tabela → estabilidade → resistência → relatório

**Pesquisa:**
- Redigir artigo: *"Multi-domain performance prediction framework for early-stage ship design: resistance, propulsion and seakeeping integration"*
- Submeter para periódico ou congresso internacional

**Marcos:**
- [ ] CLI funcional cobrindo os módulos dos Anos 1, 2 e 3
- [ ] Artigo submetido
- [ ] Relatório de desempenho completo gerado em uma única chamada

---

## ANO 4 — Otimização, Persistência e Síntese da Tese

### Objetivo do ano
Completar o ecossistema com otimização multiobjetivo e banco de dados, realizar a validação global do sistema, e escrever a tese. O Ano 4 é o mais acadêmico: mais escrita, mais análise, menos código novo.

---

### Trimestre 13 — Banco de Dados e Persistência (meses 37–39)

**Estudo de engenharia de software:**
- SQLAlchemy ORM: mapeamento objeto-relacional
- HDF5 via `h5py` para arrays grandes
- Versionamento de dados com DVC (Data Version Control)

**Desenvolvimento:**
- `database/models.py` — ORM: `Vessel`, `Hull`, `LoadingCondition`, `AnalysisResult`, `Material`
- `database/repository.py` — `save(ship)`, `load(id)`, `list_projects()`, `export_json()`, `export_hdf5()`
- Integração de DVC para versionamento de malhas e resultados de simulação
- Sistema de histórico: cada análise salva com timestamp, versão do código e parâmetros

**Pesquisa:**
- Definir esquema de dados suficientemente genérico para cobrir todos os tipos de embarcação e análise
- Comparar com formatos existentes (NAPA .ndb, Maxsurf .msd) — documentar vantagens do formato aberto

**Marcos:**
- [ ] Projeto completo salvo e recuperado do banco de dados
- [ ] Exportação para JSON e HDF5 funcional

---

### Trimestre 14 — Otimização Multiobjetivo (meses 40–42)

**Estudo de engenharia de software:**
- Algoritmos de otimização: gradiente, evolutivos, enxame de partículas
- **Pagmo2** em C++ — otimização multiobjetivo com NSGA-II, DE, PSO; paralelização nativa com OpenMP
- Thread safety em C++: `std::mutex`, `std::atomic` para avaliações paralelas de função objetivo

**Desenvolvimento:**
- `src/geometry/parametric.cpp` expandido — cascos paramétricos com 6–12 variáveis de forma (Lpp, B, T, Cb, lcb, pontos de controle da curva de boca)
- `src/optimization/problems.cpp` — problemas bem definidos:
  - Minimizar resistência ao avanço para deslocamento fixo
  - Maximizar estabilidade para dimensões fixas
  - Problema multiobjetivo: resistência vs estabilidade (frente de Pareto)
- `src/optimization/algorithms.cpp` — wrappers para NLopt e Pagmo2 com avaliação paralela via OpenMP
- Frente de Pareto exportada via pybind11 e visualizada em Python com matplotlib

**Pesquisa:**
- Este é o ponto mais original da tese: usar o ecossistema como motor de avaliação em um loop de otimização multiobjetivo
- Comparar qualidade de soluções vs tempo computacional para diferentes algoritmos

**Marcos:**
- [ ] Otimização de forma de casco funcional com restrições de estabilidade
- [ ] Frente de Pareto gerada e visualizada para pelo menos um problema

---

### Trimestre 15 — Validação Global e Quarta Publicação (meses 43–45)

**Objetivo:** validação sistemática e abrangente de todo o ecossistema.

**Desenvolvimento:**
- Suite de validação automatizada: conjunto de casos de referência com resultados conhecidos
- Relatório de benchmark: comparação módulo a módulo contra Maxsurf, NAPA, GHS, Orca3D
- Cobertura de testes ≥ 90% em todos os módulos
- Documentação final completa com `mkdocs`

**Pesquisa:**
- Redigir artigo final: *"A validated open-source ecosystem for integrated naval architecture: from geometry to multi-objective optimization"*
- Submeter para periódico de alto impacto (Ocean Engineering, Journal of Marine Science and Technology)
- Redigir capítulos da tese: introdução, revisão de literatura, metodologia, resultados

**Marcos:**
- [ ] Validação global documentada e publicada
- [ ] 4 artigos publicados ou em revisão
- [ ] 60–70% da tese redigida

---

### Trimestre 16 — Tese, Defesa e Entrega (meses 46–48)

**Desenvolvimento:**
- Correções finais de bugs encontrados durante a escrita
- Exemplos de casos de uso em Jupyter Notebook — chamando a biblioteca C++ via pybind11
- Versão 1.0 com tag no Git, release no GitHub com binários pré-compilados e pacote PyPI (wheel via `scikit-build-core`)
- Publicação do repositório como open-source com licença MIT ou Apache 2.0

**Pesquisa:**
- Redação final da tese
- Revisão com orientador
- Pré-banca (se existir na instituição)
- **Defesa pública**
- Publicação do repositório como open-source com DOI (Zenodo)

**Marcos:**
- [ ] Tese entregue à banca
- [ ] Defesa realizada
- [ ] Repositório público com licença aberta (MIT ou Apache 2.0)
- [ ] DOI registrado para citação acadêmica

---

## Resumo por Ano

| Ano | Módulos entregues | Publicações | Marco acadêmico |
|-----|-------------------|-------------|-----------------|
| **1** | Geometria, Hidrostática, Relatórios básicos | Artigo em congresso | Proposta de pesquisa aprovada |
| **2** | Estabilidade intacta/avariada, Regulatório, Estruturas, Linha de carga, Arqueação | Artigo em periódico | Qualificação de doutorado |
| **3** | Resistência, Propulsão, Seakeeping, Manobrabilidade, Sistemas auxiliares | Artigo em congresso ou periódico | Relatório de progresso ao orientador |
| **4** | Banco de dados, Otimização, Validação global | Artigo em periódico de alto impacto | Defesa e publicação open-source |

---

## Dedicação Semanal Sugerida

A carga de trabalho do doutorado não é uniforme. Uma estimativa realista:

| Frente | Horas/semana (média) |
|--------|----------------------|
| Desenvolvimento e testes | 15–20 h |
| Estudo de engenharia de software | 5–8 h (concentrado no Ano 1) |
| Leitura de artigos e revisão | 5–8 h |
| Escrita (artigos + tese) | 5–10 h (crescente no Ano 4) |
| Reuniões com orientador e grupo | 2–4 h |

**Ano 1:** mais estudo de software e menos escrita acadêmica
**Anos 2–3:** equilíbrio entre desenvolvimento e publicações
**Ano 4:** mais escrita e menos código novo

---

## Estratégia de Validação por Módulo

Cada módulo deve ser validado antes de avançar. Use esta hierarquia:

```
1. Casos analíticos (quando existem solução fechada)
   Ex.: volume de um paralelepípedo → exato

2. Casos de referência publicados
   Ex.: ITTC benchmark ships (Series 60, KCS, DTMB 5415)

3. Comparação com software comercial aceito pela indústria
   Ex.: Maxsurf, NAPA, GHS, Orca3D

4. Dados experimentais (se acessíveis)
   Ex.: resultados de tanque de provas, provas de inclinação reais
```

Documente sistematicamente: método usado, referência, erro absoluto e relativo, condições de validade.

---

## Contribuição Original da Tese

O ecossistema por si só não é contribuição suficiente para um doutorado. A contribuição precisa ser algo que **não existia antes** e que **avança o conhecimento**. Algumas possibilidades a discutir com o orientador:

1. **Método numérico novo ou aprimorado** para algum dos módulos (ex.: método de integração mais preciso para cálculo de KN em cascos não-convexos)

2. **Estabilidade avariada probabilística em open-source** — o método SOLAS 2009 ainda não tem implementação aberta e validada amplamente disponível

3. **Otimização multiobjetivo com restrições regulatórias explícitas** — usar critérios IMO como restrições duras no espaço de projeto

4. **Acoplamento resistência-seakeeping-estabilidade na fase de projeto conceitual** — a maioria das ferramentas trata esses módulos separadamente

5. **Validação sistemática e abrangente em escala** — um artigo de benchmarking rigoroso de um ecossistema open-source vs ferramentas comerciais tem valor real para a comunidade

---

## Publicações Alvo (sugestão)

| Ano | Tipo | Veículo sugerido |
|-----|------|-----------------|
| 1 | Congresso | SOBENA, PRADS, IMAM |
| 2 | Periódico | *Ocean Engineering*, *Ships and Offshore Structures* |
| 3 | Congresso | OMAE (ASME), ITTC, ou periódico |
| 4 | Periódico | *Journal of Marine Science and Technology*, *Ocean Engineering* |

---

*A maior vantagem do seu projeto em relação a outros doutorados é que o artefato é útil imediatamente para a indústria naval — e isso é raro. Cada módulo entregue já resolve um problema real, o que facilita tanto a validação quanto a receptividade das publicações.*
