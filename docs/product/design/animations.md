# Estilos de Animação

## Básico (padrão)

- Mudança de cor de idle para active
- Leve redução de escala ao pressionar
- Fade rápido ao soltar (0.03s)
- Baixo custo de renderização

## Full

- Tudo do Básico mais:
  - Ripple (círculo expandindo) ao pressionar
  - Borda pulsante ao redor da tecla
  - Escala senoidal mais pronunciada
- Maior custo de renderização (passes extras de círculo e borda)

## Durações padrão

| Parâmetro | Valor | Descrição |
|-----------|-------|-----------|
| Fade duration | 0.03s | Tempo para voltar à cor idle |
| Pulse duration | 0.35s | Duração do efeito de pulso |
| Quick press display | 0.10s | Tempo mínimo de exibição de pressionamento rápido |

## Recomendação

Manter `Básico` como padrão para baixo custo. `Full` apenas para quem aceita maior custo de renderização.
