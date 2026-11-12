# Especificação: Multi-tecla por Elemento

## Objetivo

Permitir que um elemento do overlay (ex: tecla W) seja acionado por múltiplas teclas físicas (W ou seta-para-cima, por exemplo).

## Mudança de estrutura

`struct keyboard_overlay_key_data` passa de um `capture_key` único para um array de teclas de captura:

```c
struct keyboard_overlay_key_data {
    enum keyboard_overlay_key capture_keys[N];  // antes: capture_key (único)
    ...
};
```

## Lógica de captura

Uma tecla do overlay está pressionada se **qualquer** de suas teclas de captura estiver pressionada. A sequência de pressão é o máximo das sequências das teclas capturadas.

## UI

Campo adicional nas propriedades do teclado para adicionar teclas secundárias por elemento (ex: "W" + "Seta para cima").

## Compatibilidade

Settings existentes com uma única tecla de captura devem continuar funcionando (array de tamanho 1).
