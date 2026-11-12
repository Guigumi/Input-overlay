# Plano: Exportar/Importar JSON de Layout

## Objetivo

Permitir que o usuário salve a configuração completa do teclado (layout, teclas, cores, tamanhos, animações) em um arquivo `.json` e carregue-a em outra fonte ou máquina.

## Escopo

- Exportar configuração atual para JSON via botão nas propriedades do teclado
- Importar JSON e aplicar configurações ao teclado atual
- Suportar todos os campos de `keyboard_keys_update` e visibilidade por preset
- Manter compatibilidade com settings existentes (sem quebrar configurações salvas)

## Arquivos afetados

| Arquivo | Mudança |
|---------|---------|
| `src/keyboard-overlay.c` | Adicionar botões "Exportar JSON" e "Importar JSON" nas propriedades |
| `src/keyboard-overlay-keys.c` | Funções de serializar/desserializar estado das teclas |
| `src/keyboard-overlay-layout.c` | Serializar/desserializar preset, key_size, spacing, rotation |
| `src/plugin-main.c` | (se necessário) registrar callbacks de exportação/importação |
| `docs/reference/settings.md` | Documentar novo comportamento |
| `tests/test_keyboard_keys.c` | Adicionar teste de serialização JSON |

## Etapas

### 1. Definir formato JSON
- Criar `docs/product/features/json-export.md` (já existe) com o esquema oficial
- Campos: version, layout_preset, key_size, spacing, rotation, idle_opacity, active_opacity, animation_style, render_style, tint_color, font_color, keys[] (com capture_key, character, visible)

### 2. Implementar serialização (exportar)
- Função `keyboard_keys_export_json(obs_data_t *settings, char **out_json)` em `keyboard-overlay-keys.c`
- Percorrer todas as teclas e extrair capture_key, character_setting, visible
- Extrair configurações globais do settings

### 3. Implementar desserialização (importar)
- Função `keyboard_keys_import_json(struct keyboard_overlay_gg_data *keyboard, obs_data_t *settings, const char *json)`
- Validar versão do JSON
- Aplicar valores lidos ao settings e chamar `keyboard_keys_update`

### 4. Adicionar botões na UI
- Em `keyboard_overlay_get_properties`, adicionar dois botões: "Exportar configuração" e "Importar configuração"
- Callbacks que abrem seletor de arquivo (ou usam caminho fixo temporário)

### 5. Testes
- Teste de exportação: configurar teclado, exportar, verificar que JSON contém os campos esperados
- Teste de importação: carregar JSON, verificar que teclas refletem os valores importados
- Teste de compatibilidade: JSON vazio ou parcial não quebra o teclado

## Critérios de aceitação

- [ ] Exportar produz JSON válido com todos os campos do esquema
- [ ] Importar aplica corretamente layout, tamanho, espaçamento, cores e visibilidade por tecla
- [ ] Importar JSON de versão diferente não causa crash
- [ ] Settings antigos continuam funcionando após importação
- [ ] Testes unitários passam

## Riscos

- Baixo: usa `obs_data_t` já serializável pelo OBS
- Mínimo: não altera captura de input ou renderização
