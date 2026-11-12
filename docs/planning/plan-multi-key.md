# Plano: Multi-tecla por Elemento

## Objetivo

Permitir que um único elemento do overlay (ex: tecla W) seja acionado por múltiplas teclas físicas (W ou seta-para-cima, por exemplo).

## Escopo

- Alterar `struct keyboard_overlay_key_data` para conter array de `capture_key` em vez de um único
- Lógica de pressão: tecla do overlay está pressionada se QUALQUER tecla capturada estiver pressionada
- Sequência de pressão: máximo das sequências das teclas capturadas
- UI para adicionar/remover teclas secundárias por elemento
- Compatibilidade com settings existentes (array de tamanho 1 = comportamento atual)

## Arquivos afetados

| Arquivo | Mudança |
|---------|---------|
| `src/keyboard-capture.h` | `capture_keys[]` no lugar de `capture_key` |
| `src/keyboard-capture-win32.c` | Amostrar múltiplas teclas por elemento |
| `src/keyboard-overlay-keys.c` | Lógica de pressão com múltiplas teclas, sync de captura |
| `src/keyboard-overlay.c` | UI para teclas secundárias |
| `tests/test_keyboard_keys.c` | Teste de multi-tecla |
| `docs/reference/keys.md` | Atualizar se necessário |

## Etapas

### 1. Alterar estrutura de dados
- `keyboard_overlay_key_data` ganha `capture_keys[KEYBOARD_KEY_CAPTURE_MAX]` (ex: 4) e `capture_count`
- Manter `capture_key` como campo de compatibilidade (primeiro elemento) ou remover com cuidado

### 2. Atualizar captura de teclado
- `keyboard_capture_sample` já retorna snapshot com `pressed[]` e `press_sequences[]` por índice de enum
- No overlay, para cada tecla, verificar QUALQUER uma de suas `capture_keys`
- Sequência = max de todas as sequências das teclas capturadas

### 3. Atualizar `keyboard_keys_update`
- Inicializar `capture_keys[i][0] = i` (compatibilidade com comportamento atual)
- Para OSU! mania/standard e CS2/Valorant, atribuir múltiplas teclas se configurado

### 4. Adicionar UI de teclas secundárias
- Nas propriedades de cada tecla, campo para "Tecla secundária" (texto, 1 caractere)
- Ou um campo de texto separado por vírgulas

### 5. Testes
- Teste: configurar W com secundária "Seta para cima", pressionar seta, verificar que W acende
- Teste: sequência de pressão corretamente propagada
- Teste: liberar qualquer uma das teclas solta o overlay

## Critérios de aceitação

- [ ] Uma tecla do overlay acende se qualquer tecla capturada estiver pressionada
- [ ] Soltar todas as teclas capturadas apaga o overlay
- [ ] Sequência de pressão incrementa corretamente
- [ ] Configurações antigas (uma tecla por elemento) continuam funcionando
- [ ] Testes unitários passam

## Riscos

- Médio: altera estrutura de dados central do teclado
- Mitigação: manter `capture_key` como campo legível para não quebrar settings antigos
