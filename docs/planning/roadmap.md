# Roadmap

## Versão 1.1.1 (atual)

- Build para OBS 33.0.1
- Instalação sem SmartScreen (ZIP + script PowerShell)
- DLL no novo destino do OBS 33 (`plugins\input-overlay\`)
- Refatoração: helper Raw Input compartilhado, `obs_log` sem alocação por linha
- Testes de captura de teclado

## Próximas versões (planejadas)

| Versão | Funcionalidade | Prioridade |
|--------|---------------|------------|
| 1.1.2 | Exportar/Importar JSON de layout | Alta |
| 1.1.3 | Multi-tecla por elemento | Alta |
| 1.2.0 | Suporte a teclados analógicos (Hall Effect) | Média |
| 1.2.1 | WebSocket para segundo PC | Média |
| 2.0.0 | Editor de layout arrastar/soltar | Baixa |

## Versão Linux

Consulte `docs/superpowers/specs/2026-09-27-linux-port-design.md` e `PLAN-LINUX.md` na raiz do projeto.
