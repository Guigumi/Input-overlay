# Plano: WebSocket para Segundo PC

## Objetivo

Transmitir pressionamentos de teclado/mouse de um PC (gaming) para outro (streaming) via rede local, com autenticação por token. Útil para setups de dois computadores.

## Escopo

- Servidor WebSocket independente (app de bandeja/tray) ou integrado ao plugin
- Autenticação por token de acesso
- Transmitir apenas teclas configuradas (key whitelist)
- Suporte a múltiplos clientes conectados
- Modo "apenas enviar" no PC de origem, "apenas receber" no PC de destino

## Arquivos afetados

| Arquivo | Mudança |
|---------|---------|
| Novo: `src/input-overlay-ws.c` | Servidor WebSocket (ou biblioteca leve) |
| `src/plugin-main.c` | Opção para conectar a servidor remoto ou atuar como servidor |
| `src/keyboard-capture.h` | Modo remoto: ler do WebSocket em vez de Raw Input |
| `docs/operations/` | Configuração de firewall, portas |
| `docs/reference/settings.md` | Novas propriedades WebSocket |

## Etapas

### 1. Decidir arquitetura
- Opção A: Servidor standalone separado (como o girlglock faz) — app de bandeja + plugin OBS que se conecta a ele
- Opção B: Servidor integrado ao plugin OBS — mais simples, mas acopla captura e transmissão
- Recomendação: começar com Opção A para separar preocupações

### 2. Implementar servidor WebSocket
- Biblioteca leve (ex: `libwebsockets`, `mongoose`, ou implementação mínima)
- Porta padrão (ex: 4455)
- Autenticação por token enviado no handshake

### 3. Implementar protocolo de transmissão
- Mensagem JSON: `{ "key": "W", "pressed": true, "timestamp": 123456 }`
- Apenas teclas na whitelist são transmitidas

### 4. Implementar modo receptor no plugin OBS
- O plugin se conecta ao servidor remoto em vez de capturar localmente
- Estados recebidos via WebSocket substituem o estado de captura local

### 5. Documentação de rede
- Portas a abrir no firewall do Windows
- Configuração de IP do PC de origem no PC de destino

## Critérios de aceitação

- [ ] PC de origem transmite pressionamentos via WebSocket
- [ ] PC de destino recebe e exibe no overlay
- [ ] Autenticação por token funciona
- [ ] Apenas teclas whitelisted são transmitidas
- [ ] Múltiplos clientes podem conectar simultaneamente

## Riscos

- Alto: nova dependência de rede, complexidade de firewall
- Médio: latência de rede pode afetar responsividade do overlay
- Mitigação: manter como funcionalidade opcional, desligada por padrão
