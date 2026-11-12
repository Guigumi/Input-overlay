# Painel de Desenvolvimento

## Comandos de build

```powershell
# Configurar
cmake -S . -B build_x64 --preset windows-x64

# Compilar
cmake --build build_x64 --config RelWithDebInfo

# Rodar testes
build_x64\tests\RelWithDebInfo\test_keyboard_keys.exe
build_x64\tests\RelWithDebInfo\test_keyboard_layout.exe
build_x64\tests\RelWithDebInfo\test_mouse_click.exe
build_x64\tests\RelWithDebInfo\test_mouse_trail.exe

# Instalar (OBS fechado, PowerShell como administrador)
.\install.ps1

# Empacotar release ZIP
.\package.ps1

# Gerar instalador .exe
.\build-release.ps1
```

## Estrutura de saída

```
build_x64/
├── RelWithDebInfo/
│   ├── input-overlay.dll          # Plugin compilado
│   ├── input-overlay.pdb          # Símbolos de depuração
│   └── rundir/                    # Cópia para teste rápido
│       └── RelWithDebInfo/
│           └── input-overlay.dll
└── tests/
    └── RelWithDebInfo/
        ├── test_keyboard_keys.exe
        ├── test_keyboard_layout.exe
        ├── test_mouse_click.exe
        └── test_mouse_trail.exe
```

## Device Guard / Windows Defender

Executáveis de teste não assinados podem ser bloqueados pelo Device Guard. Para rodar localmente, adicione exclusão no Windows Defender (executar como administrador):

```powershell
Add-MpPreference -ExclusionPath "C:\caminho\para\build_x64\tests\RelWithDebInfo"
```
