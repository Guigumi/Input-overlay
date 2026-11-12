# Especificação: Exportar/Importar JSON de Layout

## Objetivo

Permitir salvar a configuração atual (layout, teclas, cores, tamanhos) em um arquivo `.json` e carregá-la em outra fonte ou máquina.

## Formato do arquivo

```json
{
  "version": "1.1.2",
  "layout_preset": 0,
  "key_size": 64.0,
  "spacing": 8.0,
  "rotation": 0.0,
  "idle_opacity": 35.0,
  "active_opacity": 100.0,
  "animation_style": 0,
  "render_style": 0,
  "tint_color": 0xFFFFFF,
  "font_color": 0xFFFFFF,
  "keys": [
    {
      "index": 0,
      "capture_key": "W",
      "character": "W",
      "visible": true
    },
    {
      "index": 1,
      "capture_key": "A",
      "character": "A",
      "visible": true
    }
  ]
}
```

## Fluxo de uso

1. Usuário configura o teclado nas propriedades do OBS.
2. Clica em "Exportar JSON" → salva `.json`.
3. Em outra fonte ou máquina, clica em "Importar JSON" → carrega configuração.

## Implementação

- Usar `obs_data_t` (já serializável pelo OBS) para salvar/carregar settings.
- Serializar `layout_preset`, `key_size`, `spacing`, `rotation_deg`, cores, e por tecla: `capture_key`, `character_setting`, `visible`.
- Botões nas propriedades do teclado: "Exportar configuração" e "Importar configuração".
