# Documentação — Input-overlay

Ponto de entrada para desenvolvedores e contribuidores.

## Docs por área

| Área | Doc |
|------|-----|
| Visão geral da arquitetura | `docs/architecture/overview.md` |
| Captura de input (Raw Input, fallback) | `docs/architecture/responsibilities/capture.md` |
| Renderização (GS effects, texturas) | `docs/architecture/responsibilities/render.md` |
| Sistema de layouts | `docs/architecture/responsibilities/layout.md` |
| Painel de desenvolvimento | `docs/architecture/dev_panel.md` |
| Decisões (ADRs) | `docs/decisions/` |
| Deploy e estabilidade | `docs/operations/` |
| Planejamento e Roadmap | `docs/planning/` |
| Design e comportamento do produto | `docs/product/` |
| Referência técnica (settings, teclas, API) | `docs/reference/` |
| Especificações avançadas | `docs/superpowers/` |

## Setup local

1. Instalar Visual Studio 2022 Build Tools + CMake
2. `cmake -S . -B build_x64 --preset windows-x64`
3. `cmake --build build_x64 --config RelWithDebInfo`
4. Os testes estão em `build_x64/tests/RelWithDebInfo/`
5. Instalar o plugin: `.\install.ps1` (como administrador, OBS fechado)
6. Empacotar release: `.\package.ps1` (ZIP) ou `.\build-release.ps1` (instalador)

## Regras para agentes

Consulte `docs/AGENTS.md` para convenções e atalhos.
