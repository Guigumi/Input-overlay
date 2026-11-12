# Processo de Release

## Versão 1.1.1

O plugin é distribuído de três formas:

1. **ZIP** (recomendado): `.\package.ps1` gera `release\Input-overlay_v1.1.1.zip` com `input-overlay.dll` + `data/`. O usuário descompacta em `%PROGRAMDATA%\obs-studio\plugins\input-overlay\`.
2. **Script PowerShell**: `.\install.ps1` copia DLL e assets para a pasta do OBS (requer administrador).
3. **Instalador .exe**: `.\build-release.ps1` gera `release\Input-overlay_v1.1.1_Setup.exe` via Inno Setup.

## Local de instalação (OBS 33)

```
%PROGRAMDATA%\obs-studio\plugins\input-overlay\
├── input-overlay.dll
└── data/
    ├── icons/
    ├── images/
    ├── locale/
    └── *.effect
```

A localização antiga `bin\64bit\` fica como Legacy no OBS 33 e para de carregar no OBS 34.

## Checklist antes de publicar

- [ ] Build `RelWithDebInfo` sem erros
- [ ] 24 testes unitários passando
- [ ] Hashes do `buildspec.json` atualizados para OBS 33.0.1
- [ ] `README.md` atualizado com nova versão
- [ ] `installer.iss` com versão correta
- [ ] ZIP gerado e testado em pasta limpa
- [ ] Instalador .exe gerado e testado
- [ ] Validação visual no OBS (layouts, captura, animações)
