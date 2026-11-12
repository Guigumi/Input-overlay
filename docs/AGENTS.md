# AGENTS.md — Input-overlay

Ponto de entrada para agentes de código (Claude Code, Cursor, Codex, etc.).

## Fonte da verdade

**[docs/architecture/overview.md](docs/architecture/overview.md)** — visão geral da arquitetura e módulos.  
**[docs/reference/settings.md](docs/reference/settings.md)** — propriedades do OBS.  
**[docs/reference/keys.md](docs/reference/keys.md)** — mapeamento de teclas.

## Módulos sob demanda

Leia apenas o que a tarefa exigir:

| Arquivo | Quando ler |
|---------|------------|
| `docs/architecture/responsibilities/capture.md` | Alterar captura de teclado/mouse |
| `docs/architecture/responsibilities/render.md` | Alterar renderização, efeitos, shaders |
| `docs/architecture/responsibilities/layout.md` | Alterar posicionamento de teclas |
| `docs/product/features/json-export.md` | Implementar exportar/importar JSON |
| `docs/product/features/multi-key.md` | Implementar multi-tecla por elemento |
| `docs/operations/build.md` | Configurar ambiente de build |
| `docs/operations/troubleshooting.md` | Diagnosticar problemas comuns |

## Skills (workflows passo a passo)

Em `.agents/skills/` (quando existir):

- Ponytail — mudança mínima, revisão de código, auditoria

## Referências de design

- Cores: `docs/product/design/colors.md`
- Animações: `docs/product/design/animations.md`

## Validação

```powershell
# Build
cmake -S . -B build_x64 --preset windows-x64
cmake --build build_x64 --config RelWithDebInfo

# Testes (executar como administrador, pode ser bloqueado por Device Guard)
build_x64\tests\RelWithDebInfo\test_keyboard_keys.exe
build_x64\tests\RelWithDebInfo\test_keyboard_layout.exe
build_x64\tests\RelWithDebInfo\test_mouse_trail.exe

# Instalar plugin (OBS fechado, PowerShell como admin)
.\install.ps1

# Gerar release ZIP
.\package.ps1
```

## Regras gerais

- Nenhum `TODO`/`FIXME` sem código de acompanhamento.
- Alterações na captura de input precisam de teste que falhe quando quebrar.
- Preferir deletar código em vez de adicionar camadas.
- Toda decisão de arquitetura deve ter um ADR em `docs/decisions/`.
