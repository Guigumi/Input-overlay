# 0001 - Linux input capture with evdev and XCB

## Status
Proposto

## Contexto
O plugin precisa capturar teclado e mouse globalmente no Linux. As interfaces existentes exigem estados compartilhados, sequências monotônicas de pressionamento/clique, movimento relativo, posição do cursor e informações de monitor. A etapa inicial Linux só possui stubs. O acesso a `/dev/input` depende de permissões do sistema e, em sessões Wayland, posição global do cursor e estado de fullscreen não são universalmente disponíveis.

## Decisão
Implementar a captura de teclado, botões e movimento relativo diretamente sobre o ABI evdev do kernel, enumerando `/dev/input/event*` e lendo os descritores em uma thread dedicada. Isso evita uma dependência extra de libevdev/libinput para os eventos necessários.

Usar XCB com RandR e EWMH quando houver uma sessão X11 para nomes de monitores, posição normalizada do cursor e detecção de fullscreen. Se X11 não estiver disponível, essas capacidades retornam indisponíveis, mas a captura evdev continua funcionando.

Nesta etapa, enumerar dispositivos apenas durante a inicialização; hotplug e integração com portais Wayland ficam fora do escopo. Falta de permissão torna a captura indisponível e gera diagnóstico, mas não impede o carregamento das fontes pelo OBS.

## Consequências
- Não é adicionada dependência de runtime libevdev/libinput; o código usa o ABI Linux evdev.
- O build Linux passa a depender dos headers/desenvolvimento de XCB e XCB RandR.
- Usuários precisam de permissão para ler os dispositivos evdev, por exemplo via grupo `input` ou regra udev documentada.
- Em Wayland puro, a captura de teclas, botões e movimento relativo pode funcionar, mas posição global do cursor e game mode ficam indisponíveis.
- Dispositivos conectados após a inicialização não são descobertos nesta etapa.
