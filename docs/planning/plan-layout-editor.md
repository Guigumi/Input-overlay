# Plano: Editor de Layout Arrastar/Soltar

## Objetivo

Permitir que o usuário arraste e redimensionte teclas diretamente em uma pré-visualização ao vivo, com grade de snap, em vez de usar layouts fixos por preset.

## Escopo

- Pré-visualização ao vivo do teclado nas propriedades do OBS
- Arrastar teclas para reposicionar
- Redimensionar teclas (largura/altura)
- Grade de snap opcional (tamanho ajustável)
- Salvar posições/tamanhos nas settings (layout livre em vez de preset fixo)
- Reset para layout padrão do preset

## Arquivos afetados

| Arquivo | Mudança |
|---------|---------|
| `src/keyboard-overlay-layout.c` | Suportar posições livres (não apenas fixas por preset) |
| `src/keyboard-overlay.c` | UI de editor: arrastar, redimensionar, snap grid |
| `src/keyboard-overlay-keys.c` | Salvar `x`, `y`, `width`, `height` por tecla nas settings |
| `docs/reference/settings.md` | Novas propriedades de posição livre |
| `tests/test_keyboard_layout.c` | Teste de posição livre |

## Etapas

### 1. Mudar modelo de layout
- Atualmente: `keyboard_layout_update()` posiciona teclas com coordenadas fixas por preset
- Novo: permitir `keyboard->keys[i].x`, `y`, `width`, `height` livres, salvos nas settings
- Flag `layout_free` para indicar se usar posições salvas ou preset fixo

### 2. Implementar editor de arrastar
- Janela de propriedades do OBS com canvas de visualização
- Capturar eventos de mouse para arrastar teclas
- Atualizar posições em tempo real

### 3. Implementar redimensionamento
- Alças (handles) nas teclas para redimensionar
- Limitar tamanho mínimo/máximo

### 4. Grade de snap
- Opção "Snap to grid" com tamanho configurável (ex: 8px, 16px)
- Ao arrastar, teclas se alinham à grade

### 5. Salvar e resetar
- Salvar posições nas settings do OBS (persistente)
- Botão "Reset para padrão" volta ao layout fixo do preset

### 6. Testes
- Teste: mover tecla, salvar, reabrir, verificar que posição persistiu
- Teste: reset volta ao layout padrão
- Teste: snap grid funciona corretamente

## Critérios de aceitação

- [ ] Usuário pode arrastar teclas na pré-visualização
- [ ] Posições são salvas e restauradas entre sessões
- [ ] Reset restaura layout padrão do preset
- [ ] Snap grid funciona quando ativado
- [ ] Testes unitários passam

## Riscos

- Alto: muda o modelo mental do plugin (de fixo para livre)
- Alto: UI de arrastar/redimensionar no OBS é complexa
- Mitigação: manter como opcional, desligado por padrão; preset fixo continua disponível
