# Plano: Suporte a Teclados Analógicos / Hall Effect

## Objetivo

Detectar profundidade de pressão (analog depth) em teclados tipo Wooting/Hall Effect, permitindo exibição proporcional no overlay (tecla mais pressionada = cor mais intensa, escala maior, etc.).

## Escopo

- Capturar profundidade de pressão por tecla (0.0 a 1.0)
- Deadzone configurável (ignora pressão abaixo do limite)
- Interpolação analógica ligar/desligar
- Modos de exibição analógica (cor por profundidade, escala por profundidade)
- Suporte a dispositivos HID analógicos (Wooting, etc.)

## Arquivos afetados

| Arquivo | Mudança |
|---------|---------|
| `src/keyboard-capture.h` | Adicionar `float analog_depth` por tecla |
| `src/keyboard-capture-win32.c` | Capturar analógico via HID ou SDK (ex: AnalogSense) |
| `src/keyboard-overlay-keys.c` | Usar `analog_depth` para `color_level` em vez de binário |
| `src/keyboard-overlay-resources.c` | Renderizar cor/intensidade baseada em profundidade |
| `src/keyboard-overlay.c` | Propriedades: deadzone, modo de exibição analógico |
| `docs/product/design/` | Cores e escalas por profundidade |
| `docs/reference/settings.md` | Novas propriedades analógicas |

## Etapas

### 1. Pesquisar método de captura analógica
- Raw Input padrão do Windows não captura analógico de teclado
- Opções: HID Raw, SDK AnalogSense (como o girlglock usa), ou biblioteca própria
- Decidir qual abordagem usar no Windows

### 2. Adicionar `analog_depth` ao estado da tecla
- `keyboard_overlay_key_data` ganha `float analog_depth`
- `keyboard_capture_snapshot` ganha `float analog_depths[KEYBOARD_KEY_COUNT]`

### 3. Implementar captura
- Thread dedicada ou estender a existente para ler dispositivos HID analógicos
- Mapear dispositivo → tecla → profundidade

### 4. Atualizar renderização
- `color_level` = `analog_depth` (em vez de 0.0 ou 1.0)
- Opacidade e escala proporcionais à profundidade
- Deadzone aplicado antes de usar o valor

### 5. Adicionar propriedades de UI
- Deadzone (0-100%)
- Modo de exibição analógico: desligado / cor / escala / ambos

### 6. Testes
- Teste de deadzone: profundidade abaixo do limite = tecla não acende
- Teste de escala: profundidade 0.5 = cor em 50%
- Teste sem dispositivo analógico: comportamento binário normal (compatibilidade)

## Critérios de aceitação

- [ ] Teclados sem suporte analógico funcionam normalmente (binário)
- [ ] Teclados analógicos exibem profundidade de pressão
- [ ] Deadzone funciona corretamente
- [ ] Propriedades de UI são aplicadas ao render

## Riscos

- Alto: requer hardware para testar (teclado analógico)
- Alto: captura HID pode conflit com Raw Input existente
- Mitigação: manter como opcional, desligado por padrão
