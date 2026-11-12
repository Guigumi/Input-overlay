# Plano: Release 1.1.2

## Objetivo

Lançar a versão 1.1.2 com as funcionalidades de maior impacto e menor complexidade: Exportar/Importar JSON e Multi-tecla por elemento.

## Escopo

- Exportar/Importar JSON de layout (docs/planning/plan-json-export.md)
- Multi-tecla por elemento (docs/planning/plan-multi-key.md)
- Build para OBS 33.0.1 (já validado)
- Distribuição via ZIP + instalador .exe

## Arquivos afetados

Todos os arquivos listados nos planos individuais acima, mais:

| Arquivo | Mudança |
|---------|---------|
| `buildspec.json` | versão 1.1.2 |
| `installer.iss` | versão 1.1.2, `OutputBaseFilename=Input-overlay_v1.1.2_Setup` |
| `README.md` | changelog 1.1.2 |
| `PLAN.md` | estado atual atualizado |
| `docs/planning/roadmap.md` | marcar 1.1.2 como concluído |

## Etapas

### 1. Implementar JSON export/import
- Seguir `docs/planning/plan-json-export.md`
- Validar com testes unitários

### 2. Implementar multi-tecla
- Seguir `docs/planning/plan-multi-key.md`
- Validar com testes unitários

### 3. Atualizar versão e build
- `buildspec.json`: `version` = "1.1.2"
- `installer.iss`: `MyAppVersion` = "1.1.2", `OutputBaseFilename`
- Rebuild completo em `RelWithDebInfo`

### 4. Validar
- 24+ testes unitários passando
- Instalação manual em pasta limpa
- Validação visual no OBS 33

### 5. Gerar artefatos
- ZIP: `.\package.ps1` → `release\Input-overlay_v1.1.2.zip`
- Instalador: `.\build-release.ps1` → `release\Input-overlay_v1.1.2_Setup.exe`

### 6. Publicar
- Fazer upload dos artefatos para releases do GitHub
- Atualizar `README.md` com changelog
- Atualizar `PLAN.md` com estado atual

## Critérios de aceitação

- [ ] Build compila sem erros
- [ ] Todos os testes unitários passam
- [ ] Exportar JSON produz arquivo válido
- [ ] Importar JSON aplica configurações corretamente
- [ ] Multi-tecla funciona (qualquer tecla capturada acende o elemento)
- [ ] Instalador .exe funciona em OBS 33
- [ ] ZIP funciona em OBS 33

## Riscos

- Médio: alterações na estrutura de dados do teclado (multi-tecla)
- Baixo: JSON export/import é isolado
- Mitigação: testar exaustivamente antes de publicar
