# Solução de Problemas

## O plugin não carrega no OBS 33

**Causa:** DLL instalada na localização antiga `bin\64bit\` (Legacy).
**Solução:** Mover para `%PROGRAMDATA%\obs-studio\plugins\input-overlay\` (DLL direto na pasta, sem subpasta `bin\64bit`).

## Executáveis de teste bloqueados pelo Device Guard

**Causa:** Windows Defender bloqueia .exe não assinados.
**Solução:** Adicionar exclusão (PowerShell como admin):

```powershell
Add-MpPreference -ExclusionPath "C:\caminho\para\build_x64\tests\RelWithDebInfo"
```

## SmartScreen no instalador .exe

**Causa:** Instalador não assinado.
**Solução:** Usar a distribuição ZIP (`.\package.ps1`) ou clicar "Mais informações" → "Executar mesmo assim".

## Teclas não funcionam

**Causa:** Raw Input não disponível ou dispositivo não reconhecido.
**Solução:** O plugin usa `GetAsyncKeyState` como fallback automaticamente. Verificar logs do OBS para avisos de captura.

## Captura de teclado ou mouse indisponível no Linux

**Causa:** O usuário do OBS não tem permissão de leitura para os dispositivos `/dev/input/event*`.
**Solução:** Verificar os avisos do OBS e configurar acesso local pelo grupo `input` ou por uma regra udev administrada pelo sistema. Reconectar a sessão após mudar de grupo. Não aplicar `chmod 666` permanente aos dispositivos.

## Posição do cursor indisponível no Wayland

**Causa:** Wayland não oferece posição global do cursor por XCB/RandR quando não há um servidor X11 acessível.
**Solução:** A captura evdev de teclas, botões e movimento relativo continua disponível; posição global, monitores e game mode ficam indisponíveis nesta versão em Wayland puro.

## Teclas presas após troca de layout

**Causa:** Estado de captura não reiniciado corretamente.
**Solução:** Reportar issue com passos para reproduzir.
