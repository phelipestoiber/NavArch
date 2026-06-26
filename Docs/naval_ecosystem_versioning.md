# Esquema de Versionamento — Ecossistema de Engenharia Naval
## v0.01.00 até v1.00.00

---

## 1. Filosofia do Versionamento

Este projeto não segue SemVer puro (MAJOR.MINOR.PATCH) porque o objetivo nos primeiros 4 anos não é comunicar "compatibilidade de API" para consumidores externos — é **comunicar progresso estrutural de um ecossistema que está sendo construído módulo por módulo**, de forma que cada peça seja testável, validável e citável isoladamente (essencial numa tese de doutorado).

Por isso adotamos um esquema de três níveis:

```
v 0 . XX . YY
  │   │    │
  │   │    └─ Sub-versão: uma SUBPARTE de um módulo (um arquivo/responsabilidade)
  │   └────── Versão de módulo: um MÓDULO completo e validado
  └────────── Major: 0 = ecossistema em construção (beta). 1 = primeira release estável
```

### Regras centrais

1. **Todo o projeto vive em `v0.XX.YY` até a Fase de Síntese (Ano 4)**, quando se torna `v1.0.0`. O `0` inicial sinaliza honestamente: "isto ainda está em validação ativa, use com cautela científica."

2. **XX é o número do módulo**, fixo e sequencial, na ordem de implementação definida no roadmap (não em ordem alfabética). `v0.01` é sempre Geometria, `v0.02` é sempre Hidrostática, etc. — mesmo que você revisite o módulo 1 depois de implementar o módulo 10, a tag de release usa o XX correspondente ao módulo que mudou.

3. **YY é a sub-versão dentro do módulo**, incrementada a cada subcomponente que passa de "implementado" para "testado e validado". `v0.01.01` pode ser "leitura de STL/OBJ", `v0.01.02` "fatiamento de seções", `v0.01.03` "casco paramétrico", etc.

4. **Um módulo "fecha" (está completo) quando todas as suas sub-versões somam a um release final** — marcado como `v0.XX.99` para indicar "módulo estável, pronto para ser consumido por outros módulos sem mudanças de breaking change".

5. **Tags Git seguem exatamente os números de versão** (`git tag v0.03.02`), e cada tag corresponde a um commit em que `ctest` passa 100% e a cobertura mínima da fase foi atingida.

6. **CHANGELOG.md é a fonte de verdade.** Toda tag tem uma entrada correspondente. Se não está no changelog, não é uma versão oficial — é um commit experimental.

### Por que isso importa para uma tese

Cada `v0.XX.99` (módulo fechado) é um **marco citável**: você pode dizer na tese "a versão v0.09.99 do módulo de estabilidade avariada foi validada contra GHS com erro médio de 2,3%" e isso corresponde a um commit imutável no Git, rastreável e reproduzível — exatamente o tipo de rigor que uma banca espera.

### O que NÃO fazer

- Não pule números de XX. Se você abandonar um módulo planejado, marque-o como `DEPRECATED` no changelog mas mantenha o número reservado (evita confusão futura).
- Não reutilize YY depois de um refactor — sempre incremente. Se `v0.03.04` foi "GZ curve v1" e você reescreveu o algoritmo, é `v0.03.05`, nunca um novo `v0.03.04`.
- Não misture mudanças de dois módulos diferentes numa única tag. Um commit de tag = um módulo = um XX.

---

## 2. Tabela-Mestra dos Módulos

| XX | Módulo | Diretório | Paradigma dominante | Nº sub-versões previstas | Fase do roadmap |
|----|--------|-----------|---------------------|--------------------------|------------------|
| **01** | Fundação & Ambiente | `cmake/`, `.github/`, `tests/fixtures/` | — (infraestrutura) | 5 | Fase 0 |
| **02** | Geometria 3D | `geometry/` | DoD (Eigen + CGAL) | 6 | Fase 1 |
| **03** | Hidrostática | `hydrostatics/` | DoD (Eigen) | 5 | Fase 1 |
| **04** | Núcleo do Domínio (Core) | `core/` | OO | 5 | Fase 1 |
| **05** | Estabilidade Intacta | `stability/intact` | DoD + OO | 6 | Fase 2 |
| **06** | Regulatório — IMO Intacta | `regulatory/criteria/imo_intact` | Funcional puro | 5 | Fase 2 |
| **07** | Gerenciamento de Carregamento | `load_management/` | OO | 5 | Fase 3 |
| **08** | Visualização & Relatórios | `visualization/`, `reports/` | Funcional + Template | 6 | Fase 4 |
| **09** | Estabilidade Avariada | `stability/damage` | DoD + OO | 7 | Fase 5 |
| **10** | Arqueação & Linha de Carga | `stability/tonnage`, `load_line/` | Funcional | 4 | Fase 5 |
| **11** | Resistência ao Avanço | `hydrodynamics/resistance/` | DoD / Strategy | 6 | Fase 6 |
| **12** | Propulsão | `hydrodynamics/propulsion/` | DoD | 5 | Fase 6 |
| **13** | Estruturas | `structures/` | DoD | 6 | Fase 7 |
| **14** | Sistemas Auxiliares | `systems/` | OO | 6 | Fase 8 |
| **15** | Seakeeping | `hydrodynamics/seakeeping/` | DoD (FFTW3) | 6 | Fase 9 |
| **16** | Manobrabilidade | `hydrodynamics/maneuvering/` | DoD (Boost.Odeint) | 5 | Fase 9 |
| **17** | Banco de Dados & Persistência | `database/` | OO | 5 | Fase 10 |
| **18** | Otimização Multiobjetivo | `optimization/` | Funcional + OO (Pagmo2) | 6 | Fase 11 |
| **19** | Validação Global & Benchmarking | `tests/benchmarks/` | — (validação cruzada) | 4 | Fase 12 |
| **20** | Release v1.0 & Empacotamento | `packaging/`, `bindings/` | — (distribuição) | 4 | Fase 13 |

**Total: 20 módulos, ~103 sub-versões previstas ao longo de 4 anos.**

> **Por que 20 e não 15:** o roadmap original tinha 15 áreas temáticas de engenharia naval, mas para versionamento eu separei responsabilidades que têm ciclos de vida e validações independentes — por exemplo, "Hidrodinâmica" do roadmap se tornou 4 módulos de versionamento (Resistência, Propulsão, Seakeeping, Manobrabilidade) porque cada um tem seus próprios artigos, benchmarks e datasets de validação. Da mesma forma, Fundação/Ambiente e Validação Global ganharam números próprios porque são marcos reais do projeto que precisam ser rastreados com a mesma disciplina, mesmo não sendo "engenharia naval" em si.

---

## 3. Detalhamento Módulo por Módulo

Cada módulo abaixo lista as sub-versões `v0.XX.YY` propostas, com critério de "pronto" (Definition of Done) para cada uma.

---

### v0.01 — Fundação & Ambiente

| Versão | Conteúdo | Definition of Done |
|--------|----------|---------------------|
| `v0.01.01` | Estrutura de diretórios + CMake raiz | `cmake -B build` configura sem erro |
| `v0.01.02` | Conan 2 + dependências base (Eigen, GTest, spdlog) | `conan install` resolve todas as deps |
| `v0.01.03` | CI no GitHub Actions (GCC + Clang) | Pipeline verde em ambos compiladores |
| `v0.01.04` | clang-format + clang-tidy + pre-commit | Hooks bloqueiam commit mal formatado |
| `v0.01.05` | Fixture: casco de Wigley paramétrico | Gera STL válido com volume analítico conhecido |
| **`v0.01.99`** | **Módulo fechado** | Ambiente 100% reproduzível via Docker, documentado no README |

---

### v0.02 — Geometria 3D

| Versão | Conteúdo | Definition of Done |
|--------|----------|---------------------|
| `v0.02.01` | Parser STL (ASCII + binário) | Lê e reconstrói malha de teste sem perda |
| `v0.02.02` | Parser OBJ | Idem, com normais e UV opcionais |
| `v0.02.03` | Fatiamento de malha com CGAL (seções transversais) | Erro de área < 0,1% vs analítico (paralelepípedo) |
| `v0.02.04` | Cálculo de volume e centroide 3D | Erro < 0,1% vs semi-esfera analítica |
| `v0.02.05` | Casco paramétrico (Wigley, Series 60) | Gera malha válida para qualquer Lpp, B, T |
| `v0.02.06` | Exportação para VTK | Visualizável no ParaView sem erro |
| **`v0.02.99`** | **Módulo fechado** | Cobertura ≥ 85%, benchmark de performance documentado |

---

### v0.03 — Hidrostática

| Versão | Conteúdo | Definition of Done |
|--------|----------|---------------------|
| `v0.03.01` | Kernel: deslocamento (integração trapezoidal, Eigen) | Erro < 0,01% vs analítico |
| `v0.03.02` | Kernel: LCB, LCF | Validado com Wigley hull |
| `v0.03.03` | Kernel: KB, BM, KM | Validado com Wigley hull |
| `v0.03.04` | Coeficientes de forma (Cb, Cm, Cp, Cw) | Comparado com valores publicados de Series 60 |
| `v0.03.05` | Geração de tabela hidrostática completa (múltiplos calados/trim) | Validado contra Maxsurf (erro < 0,5%) |
| **`v0.03.99`** | **Módulo fechado** | Artigo de benchmarking submetido (congresso) |

---

### v0.04 — Núcleo do Domínio (Core)

| Versão | Conteúdo | Definition of Done |
|--------|----------|---------------------|
| `v0.04.01` | Classe `Hull` (encapsula geometria) | Interface estável, testes unitários |
| `v0.04.02` | Classe `Ship` (orquestração) | `ship.hydrostatic_table()` funcional |
| `v0.04.03` | Classe `Tank` | Curvas de capacidade, permeabilidade |
| `v0.04.04` | Classe `Compartment` | Preparado para módulo de avaria (v0.09) |
| `v0.04.05` | Bindings pybind11 do core | Importável em Python: `from naval import Ship` |
| **`v0.04.99`** | **Módulo fechado** | API pública documentada com Doxygen |

---

### v0.05 — Estabilidade Intacta

| Versão | Conteúdo | Definition of Done |
|--------|----------|---------------------|
| `v0.05.01` | Curvas KN (braços de endireitamento, CG na quilha) | Validado com Wigley hull |
| `v0.05.02` | Curva GZ para um dado KG | Erro < 1% vs Maxsurf |
| `v0.05.03` | Ângulo de equilíbrio, GM inicial/dinâmico | Validado |
| `v0.05.04` | Integração com `LoadingCondition` (v0.07 antecipado) | GZ por condição de carregamento |
| `v0.05.05` | Visualização da curva GZ (matplotlib) | Gráfico gerado automaticamente |
| `v0.05.06` | Validação cruzada multi-casco (3 cascos) | Erro médio documentado em relatório técnico |
| **`v0.05.99`** | **Módulo fechado** | Validado contra Maxsurf/Hydromax para 3 cascos distintos |

---

### v0.06 — Regulatório — IMO Intacta

| Versão | Conteúdo | Definition of Done |
|--------|----------|---------------------|
| `v0.06.01` | Critério: área 0°–30° ≥ 0,055 m·rad | TDD: teste escrito antes da função |
| `v0.06.02` | Critério: área 0°–40° ≥ 0,090 m·rad | TDD |
| `v0.06.03` | Critério: área 30°–40° ≥ 0,030 m·rad; GZmax ≥ 0,20m | TDD |
| `v0.06.04` | Critério: GM inicial ≥ 0,15m; ângulo de alagamento | TDD |
| `v0.06.05` | `checker.cpp` — agrega todos os critérios, gera relatório dict | Output: `{critério: (passou, margem, msg)}` |
| **`v0.06.99`** | **Módulo fechado** | 100% dos critérios IS Code 2008 testados e documentados |

---

### v0.07 — Gerenciamento de Carregamento

| Versão | Conteúdo | Definition of Done |
|--------|----------|---------------------|
| `v0.07.01` | `LoadingCondition`, `WeightItem` | Estrutura de dados validada |
| `v0.07.02` | Condições padrão (plena carga, lastro, meia carga) | 3 condições geradas automaticamente |
| `v0.07.03` | Cálculo de CG composto | Validado contra cálculo manual de referência |
| `v0.07.04` | Cálculo de trim de equilíbrio | Validado contra Maxsurf |
| `v0.07.05` | Integração completa com estabilidade (v0.05) | `ship.intact_stability(condition)` end-to-end |
| **`v0.07.99`** | **Módulo fechado** | Engenheiro define tanques/pesos; GZ calculado automaticamente |

---

### v0.08 — Visualização & Relatórios

| Versão | Conteúdo | Definition of Done |
|--------|----------|---------------------|
| `v0.08.01` | Gráficos 2D: curva GZ, hidrostáticas (matplotlib/plotly) | Renderiza sem erro para qualquer dataset |
| `v0.08.02` | Visualização 3D do casco (PyVista) | Linha d'água e calado visíveis interativamente |
| `v0.08.03` | Template LaTeX: relatório de estabilidade | Compila para PDF sem erro |
| `v0.08.04` | Template: prova de inclinação | PDF gerado a partir de CSV de exemplo |
| `v0.08.05` | `generator.py` — preenchimento automático de templates | Relatório completo gerado em uma chamada |
| `v0.08.06` | Exportação HTML (alternativa ao LaTeX) | HTML responsivo gerado |
| **`v0.08.99`** | **Módulo fechado** | Booklet de estabilidade completo gerado automaticamente |

---

### v0.09 — Estabilidade Avariada

| Versão | Conteúdo | Definition of Done |
|--------|----------|---------------------|
| `v0.09.01` | Definição de compartimentos com permeabilidade | Estrutura validada |
| `v0.09.02` | Algoritmo *lost buoyancy* | Validado com cenário de 1 compartimento conhecido |
| `v0.09.03` | Algoritmo *added weight* | Idem |
| `v0.09.04` | Inundação progressiva entre compartimentos | Validado com cenário multi-compartimento |
| `v0.09.05` | Curva GZ avariada | Comparado com GHS |
| `v0.09.06` | Critérios SOLAS Ch. II-1 (determinístico) | TDD para cada critério |
| `v0.09.07` | Método probabilístico SOLAS 2009 (contribuição original) | Validado contra caso publicado na literatura |
| **`v0.09.99`** | **Módulo fechado** | Artigo de validação submetido a periódico |

---

### v0.10 — Arqueação & Linha de Carga

| Versão | Conteúdo | Definition of Done |
|--------|----------|---------------------|
| `v0.10.01` | Arqueação bruta (ITC 69) | Validado contra certificado real de navio conhecido |
| `v0.10.02` | Arqueação líquida (ITC 69) | Idem |
| `v0.10.03` | Bordo livre mínimo (ICLL 66) | Validado contra cálculo manual |
| `v0.10.04` | Verificação de aberturas e linha de convés | Critérios testados |
| **`v0.10.99`** | **Módulo fechado** | Conformidade ITC 69 e ICLL 66 documentada |

---

### v0.11 — Resistência ao Avanço

| Versão | Conteúdo | Definition of Done |
|--------|----------|---------------------|
| `v0.11.01` | Interface `ResistanceMethod` (Strategy) | Classe base abstrata definida |
| `v0.11.02` | Método Holtrop-Mennen completo | Erro médio < 5% vs dados ITTC |
| `v0.11.03` | Método Hollenbach | Validado para navios de carga modernos |
| `v0.11.04` | Método Savitsky (planeio) | Validado para embarcações rápidas |
| `v0.11.05` | Curvas de resistência total vs velocidade | Gráfico automático |
| `v0.11.06` | Benchmark sistemático (3+ métodos, casos ITTC) | Relatório de erro por método e faixa de Fn |
| **`v0.11.99`** | **Módulo fechado** | Artigo submetido com validação ITTC |

---

### v0.12 — Propulsão

| Versão | Conteúdo | Definition of Done |
|--------|----------|---------------------|
| `v0.12.01` | Séries B de Wageningen (KT, KQ vs J) | Validado contra diagramas publicados |
| `v0.12.02` | Séries Ka (hélice em duto) | Idem |
| `v0.12.03` | Critério de cavitação de Burrill | Validado |
| `v0.12.04` | Integração casco-motor-hélice | Previsão de velocidade de serviço |
| `v0.12.05` | `design_propeller()` — função de projeto automático | Retorna D, P/D, nº pás, eficiência |
| **`v0.12.99`** | **Módulo fechado** | Validado contra caso publicado de embarcação real |

---

### v0.13 — Estruturas

| Versão | Conteúdo | Definition of Done |
|--------|----------|---------------------|
| `v0.13.01` | Propriedades de seção mestra (área, inércia) | Validado contra cálculo manual |
| `v0.13.02` | Módulo resistente de seção | Idem |
| `v0.13.03` | Distribuição de peso e empuxo ao longo do navio | Validado |
| `v0.13.04` | Força cortante e momento fletor (água tranquila) | Comparado com Maxsurf/GHS |
| `v0.13.05` | Verificação de módulo mínimo (regra de classificadora simplificada) | Critério pass/fail testado |
| `v0.13.06` | Interface para FEM externo (deal.II/CalculiX) | Exporta malha + carrega resultado |
| **`v0.13.99`** | **Módulo fechado** | Diagrama de esforços gerado automaticamente e validado |

---

### v0.14 — Sistemas Auxiliares

| Versão | Conteúdo | Definition of Done |
|--------|----------|---------------------|
| `v0.14.01` | Balanço elétrico — modo mar | Validado contra exemplo de referência |
| `v0.14.02` | Balanço elétrico — modo porto/manobra/emergência | Idem |
| `v0.14.03` | Perda de carga em tubulação (Darcy-Weisbach) | Validado contra cálculo manual |
| `v0.14.04` | Seleção de bombas (curva sistema vs bomba) | Ponto de operação calculado corretamente |
| `v0.14.05` | Carga térmica HVAC por compartimento | Validado contra exemplo simplificado |
| `v0.14.06` | Dimensionamento de dutos | Critério de velocidade de ar respeitado |
| **`v0.14.99`** | **Módulo fechado** | 3 sistemas (elétrico, tubulação, HVAC) documentados e testados |

---

### v0.15 — Seakeeping

| Versão | Conteúdo | Definition of Done |
|--------|----------|---------------------|
| `v0.15.01` | Teoria de fatias 2D (strip theory) — coeficientes hidrodinâmicos | Validado contra caso publicado |
| `v0.15.02` | RAOs para heave e pitch | Comparado com dados experimentais/literatura |
| `v0.15.03` | RAOs para 6 DoF completos | Idem |
| `v0.15.04` | Espectros de resposta em mar irregular (FFTW3) | Validado contra espectro de Pierson-Moskowitz |
| `v0.15.05` | Critérios de conforto/operabilidade (NORDFORSK) | Implementado e testado |
| `v0.15.06` | Visualização de RAOs | Gráfico polar/cartesiano automático |
| **`v0.15.99`** | **Módulo fechado** | Validado contra dados de literatura/ITTC para 2+ cascos |

---

### v0.16 — Manobrabilidade

| Versão | Conteúdo | Definition of Done |
|--------|----------|---------------------|
| `v0.16.01` | Derivadas hidrodinâmicas (método de Clarke) | Validado contra dados publicados |
| `v0.16.02` | Equações de movimento (3 DoF) com Boost.Odeint | Integração numérica estável |
| `v0.16.03` | Simulação zig-zag 10°/10° | Índices comparados com critérios IMO |
| `v0.16.04` | Simulação de círculo de giro | Diâmetro de giro calculado |
| `v0.16.05` | Simulação de manobra de parada | Distância de parada calculada |
| **`v0.16.99`** | **Módulo fechado** | Validado contra caso publicado ou software comercial (Seaman) |

---

### v0.17 — Banco de Dados & Persistência

| Versão | Conteúdo | Definition of Done |
|--------|----------|---------------------|
| `v0.17.01` | Serialização de `Ship`/`Hull` em HDF5 | Roundtrip sem perda de dados |
| `v0.17.02` | Serialização em JSON (nlohmann/json) | Idem, legível por humano |
| `v0.17.03` | `repository.save()` / `load()` / `list_projects()` | API funcional e testada |
| `v0.17.04` | Integração com DVC para versionamento de malhas/resultados | Histórico rastreável no Git |
| `v0.17.05` | Sistema de histórico (timestamp + hash de commit + parâmetros) | Cada análise é rastreável à versão exata do código |
| **`v0.17.99`** | **Módulo fechado** | Projeto completo salvo/recuperado sem perda, com histórico |

---

### v0.18 — Otimização Multiobjetivo

| Versão | Conteúdo | Definition of Done |
|--------|----------|---------------------|
| `v0.18.01` | Casco paramétrico expandido (6–12 variáveis de forma) | Gera geometria válida em todo o espaço de busca |
| `v0.18.02` | Problema: minimizar resistência (deslocamento fixo) | Convergência demonstrada |
| `v0.18.03` | Problema: maximizar estabilidade (dimensões fixas) | Idem |
| `v0.18.04` | Wrapper NLopt (otimização local/gradiente) | Resultado validado contra solução conhecida |
| `v0.18.05` | Wrapper Pagmo2 (NSGA-II, DE, PSO) com OpenMP | Frente de Pareto gerada |
| `v0.18.06` | Problema multiobjetivo: resistência vs estabilidade | Frente de Pareto validada e visualizada |
| **`v0.18.99`** | **Módulo fechado** | Otimização completa com restrições regulatórias documentada |

---

### v0.19 — Validação Global & Benchmarking

| Versão | Conteúdo | Definition of Done |
|--------|----------|---------------------|
| `v0.19.01` | Suite de validação automatizada (casos de referência) | Roda em CI a cada release de módulo |
| `v0.19.02` | Relatório de benchmark módulo a módulo (vs Maxsurf, NAPA, GHS) | Documento técnico completo |
| `v0.19.03` | Cobertura de testes ≥ 90% em todos os módulos | Relatório `lcov` consolidado |
| `v0.19.04` | Documentação completa (Doxygen + mkdocs) | Site de documentação publicado |
| **`v0.19.99`** | **Módulo fechado** | Validação global publicada como artigo de periódico |

---

### v0.20 — Release v1.0 & Empacotamento

| Versão | Conteúdo | Definition of Done |
|--------|----------|---------------------|
| `v0.20.01` | Bindings pybind11 finais (todos os módulos expostos) | API Python estável e documentada |
| `v0.20.02` | Empacotamento PyPI (wheel via scikit-build-core) | `pip install naval-eco` funcional |
| `v0.20.03` | Exemplos e tutoriais Jupyter Notebook | 5+ notebooks cobrindo casos de uso reais |
| `v0.20.04` | Release no GitHub com binários pré-compilados | Release notes completas |
| **`v1.00.00`** | **PRIMEIRA RELEASE ESTÁVEL** | Repositório público, licença MIT/Apache 2.0, DOI Zenodo registrado |

---

## 4. Convenção de Branches Git

```
main                          ← apenas tags estáveis (v0.XX.99 e v1.0.0); protegida
│
├── develop                   ← integração contínua entre módulos; sempre compilável
│   │
│   ├── module/02-geometry          ← desenvolvimento do módulo 02 completo
│   │   ├── feature/02-stl-parser         → vira v0.02.01
│   │   ├── feature/02-obj-parser         → vira v0.02.02
│   │   ├── feature/02-mesh-slicing       → vira v0.02.03
│   │   └── feature/02-parametric-hull    → vira v0.02.05
│   │
│   ├── module/05-stability-intact
│   │   ├── feature/05-kn-curves          → vira v0.05.01
│   │   └── feature/05-gz-curves          → vira v0.05.02
│   │
│   └── module/09-stability-damage
│       ├── feature/09-lost-buoyancy      → vira v0.09.02
│       └── feature/09-solas-2009         → vira v0.09.07
│
├── hotfix/v0.03.04-kb-sign-error    ← correção urgente em módulo já fechado
│
└── research/probabilistic-damage    ← experimentação sem compromisso de merge
```

### Regras de fluxo

1. **`feature/XX-nome-curto`** nasce de `module/XX-nome-do-modulo`, nunca direto de `develop`.
2. Ao completar uma sub-versão, faça merge de `feature/*` em `module/XX-*` e crie a tag **imediatamente**:
   ```bash
   git checkout module/02-geometry
   git merge feature/02-stl-parser
   git tag -a v0.02.01 -m "Geometry: STL parser (ASCII + binary)"
   git push origin v0.02.01
   ```
3. Quando todas as sub-versões de um módulo estão prontas, faça merge de `module/XX-*` em `develop`, depois em `main`, e crie a tag `v0.XX.99`:
   ```bash
   git checkout main
   git merge develop
   git tag -a v0.09.99 -m "Module 09 (Damage Stability) CLOSED — validated vs GHS"
   git push origin v0.09.99
   ```
4. **`hotfix/*`** só existe para corrigir bugs em módulos já com `v0.XX.99` — nunca para desenvolvimento novo. Gera uma nova sub-versão (`v0.03.06` mesmo que o módulo já estivesse "fechado" em `v0.03.99`) e um novo `v0.03.99` revisado.
5. **`research/*`** é para explorar ideias sem compromisso — útil para a contribuição original da tese (ex.: testar uma abordagem nova de inundação progressiva antes de comprometer no módulo 09).

### Nomenclatura de tags — resumo

| Padrão | Significado | Exemplo |
|--------|-------------|---------|
| `v0.XX.YY` | Sub-versão dentro do módulo XX | `v0.05.03` |
| `v0.XX.99` | Módulo XX fechado e validado | `v0.05.99` |
| `v1.00.00` | Primeira release estável do ecossistema completo | `v1.00.00` |
| `v1.00.0N` | Patch pós-release (bug fix sem nova feature) | `v1.00.01` |
| `v1.0N.00` | Nova feature pós-release (ex.: novo método de resistência) | `v1.01.00` |

---

## 5. Exemplo de CHANGELOG.md

```markdown
# Changelog

Todas as mudanças notáveis deste projeto são documentadas aqui.
Formato baseado em Keep a Changelog (keepachangelog.com).
Versionamento próprio: ver VERSIONING.md para o esquema v0.XX.YY.

## [Unreleased]
### Em andamento
- Módulo 11 (Resistência): implementando método Hollenbach (v0.11.03)

---

## [v0.09.99] — 2027-08-15 — MÓDULO 09 FECHADO: Estabilidade Avariada
### Added
- Método probabilístico SOLAS 2009 completo (v0.09.07)
- Critérios SOLAS Ch. II-1 determinísticos (v0.09.06)
### Validated
- Comparação com GHS para 3 cenários de inundação — erro médio 2,3%
### Publications
- Artigo submetido: "Open-source probabilistic damage stability assessment" (Ocean Engineering)

## [v0.09.07] — 2027-08-10
### Added
- `stability/damage/solas_probabilistic.cpp` — método SOLAS 2009
- Testes GoogleTest: 8 cenários de inundação progressiva
### Notes
- Validado contra caso publicado em Vassalos (2009), erro de 3,1% no índice de atendimento

## [v0.09.06] — 2027-07-28
### Added
- `regulatory/criteria/imo_damage.cpp` — critérios SOLAS Ch. II-1
- GZ residual ≥ 0,10 m; ângulo de equilíbrio ≤ 15°; área 0–20° ≥ 0,0175 m·rad
### Fixed
- Correção de sinal no cálculo de braço de inundação (afetava v0.09.04)

## [v0.09.05] — 2027-07-12
### Added
- Curva GZ avariada — `stability/damage/damage_gz.cpp`
### Validated
- Comparado com GHS — diferença máxima de 4 cm no GZ avariado a 20°

## [v0.09.04] — 2027-06-30
### Added
- Inundação progressiva entre compartimentos conectados
### Known Issues
- Bug de sinal identificado e corrigido em v0.09.06 — resultados anteriores
  a esta data devem ser recalculados

## [v0.09.03] — 2027-06-15
### Added
- Algoritmo *added weight*

## [v0.09.02] — 2027-06-01
### Added
- Algoritmo *lost buoyancy*
### Validated
- Cenário de 1 compartimento — validado contra solução analítica de Tupper (2013)

## [v0.09.01] — 2027-05-20
### Added
- `Compartment` estendido com permeabilidade e grupo de inundação

---

## [v0.08.99] — 2027-04-10 — MÓDULO 08 FECHADO: Visualização & Relatórios
### Added
- Geração completa de booklet de estabilidade em PDF (LaTeX)
- Visualização 3D interativa do casco (PyVista)

## [v0.08.01] até [v0.08.06]
(ver histórico completo de tags no repositório)

---

## [v0.07.99] — 2027-02-15 — MÓDULO 07 FECHADO: Gerenciamento de Carregamento

---

## [Breaking Changes]
### v0.09.06
- A assinatura de `compute_damage_gz()` mudou: parâmetro `flooding_arm` agora é
  obrigatório. Código que chama esta função em versões anteriores precisa ser
  atualizado.
```

### Convenções dentro do CHANGELOG

- **Added** — nova funcionalidade
- **Changed** — mudança de comportamento existente
- **Fixed** — correção de bug
- **Validated** — resultado de validação contra referência externa (Maxsurf, GHS, ITTC, dados experimentais) — **seção exclusiva deste projeto**, não padrão do Keep a Changelog, mas essencial para rastreabilidade científica
- **Publications** — vincula a versão a artigos submetidos/publicados — também exclusiva, crucial para a tese
- **Known Issues** — problemas identificados mas não resolvidos na versão
- **Breaking Changes** — mudanças de API que quebram compatibilidade com módulos dependentes

---

## 6. Arquivo VERSIONING.md (resumo para o repositório)

Crie este arquivo na raiz do projeto, ao lado do CHANGELOG.md, como referência rápida para colaboradores:

```markdown
# Esquema de Versionamento

Este projeto usa um esquema próprio: v0.XX.YY

- 0        -> ecossistema em construção (beta científico)
- XX       -> número do módulo (fixo, ver MODULES.md)
- YY       -> sub-versão dentro do módulo
- XX.99    -> módulo fechado e validado
- v1.0.0   -> primeira release estável (todos os módulos fechados)

Ver VERSIONING_FULL.md para o detalhamento completo de cada módulo
e seu critério de "Definition of Done".

Tags Git devem corresponder exatamente a entradas no CHANGELOG.md.
Nenhuma tag é criada sem: (1) testes passando 100% no CI, (2) cobertura
mínima da fase atingida, (3) entrada correspondente no changelog.
```

---

## 7. Dashboard de Progresso (sugestão de tracking)

Para acompanhar visualmente o progresso ao longo dos 4 anos, mantenha uma tabela viva (pode ser um `PROGRESS.md` ou um board no GitHub Projects):

| Módulo | Status | Última versão | % concluído | Validado contra |
|--------|--------|---------------|--------------|------------------|
| 01 — Fundação | Fechado | v0.01.99 | 100% | — |
| 02 — Geometria | Fechado | v0.02.99 | 100% | Soluções analíticas |
| 03 — Hidrostática | Fechado | v0.03.99 | 100% | Maxsurf |
| 04 — Core | Fechado | v0.04.99 | 100% | — |
| 05 — Estabilidade Intacta | Fechado | v0.05.99 | 100% | Maxsurf/Hydromax |
| 06 — Regulatório IMO | Fechado | v0.06.99 | 100% | IS Code 2008 |
| 07 — Carregamento | Fechado | v0.07.99 | 100% | — |
| 08 — Visualização | Fechado | v0.08.99 | 100% | — |
| 09 — Estab. Avariada | Em progresso | v0.09.06 | 85% | GHS |
| 10 — Arqueação/Linha de Carga | Não iniciado | — | 0% | — |
| 11 — Resistência | Não iniciado | — | 0% | — |
| ... | | | | |
| 20 — Release v1.0 | Não iniciado | — | 0% | — |

Legenda: **Fechado** · **Em progresso** · **Bloqueado** · **Não iniciado**

---

## 8. Relação com as Fases do Roadmap de Implementação

Para manter os documentos consistentes entre si, esta é a correspondência entre o esquema de versionamento e as Fases do roadmap original:

| Fase do Roadmap | Módulos de versionamento | Ano do PhD |
|------------------|---------------------------|------------|
| Fase 0 — Fundação | v0.01 | Ano 1, T1 |
| Fase 1 — Geometria e Hidrostática | v0.02, v0.03, v0.04 | Ano 1, T2–T3 |
| Fase 2 — Estabilidade intacta e regulatório | v0.05, v0.06 | Ano 2, T5–T6 |
| Fase 3 — Gerenciamento de carregamento | v0.07 | Ano 2, T6 |
| Fase 4 — Visualização e relatórios | v0.08 | Ano 1, T4 (antecipado) |
| Fase 5 — Estabilidade avariada e arqueação | v0.09, v0.10 | Ano 2, T7 |
| Fase 6 — Resistência e propulsão | v0.11, v0.12 | Ano 3, T9–T10 |
| Fase 7 — Estruturas | v0.13 | Ano 2, T8 |
| Fase 8 — Sistemas auxiliares | v0.14 | Ano 3, T11 |
| Fase 9 — Seakeeping e manobrabilidade | v0.15, v0.16 | Ano 3, T10–T11 |
| Fase 10 — Banco de dados | v0.17 | Ano 4, T13 |
| Fase 11 — Otimização | v0.18 | Ano 4, T14 |
| Fase 12 — Validação global | v0.19 | Ano 4, T15 |
| Fase 13 — Release e defesa | v0.20 → v1.00.00 | Ano 4, T16 |

> **Nota:** a Fase 4 (visualização/relatórios) aparece antes na tabela de versionamento (v0.08) do que cronologicamente no roadmap dos 4 anos, porque ter relatórios funcionando cedo (já no Ano 1) acelera a obtenção do primeiro artigo publicável. Ajuste a ordem real de implementação conforme a conveniência, mas mantenha a numeração XX fixa conforme definida aqui — é a identidade do módulo, não sua data de implementação.

---

*Este documento deve ser versionado junto com o próprio código, em `VERSIONING.md` na raiz do repositório, e atualizado a cada novo módulo adicionado ao planejamento.*
