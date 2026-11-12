# Build

## Pré-requisitos

- Visual Studio 2022 Build Tools (carga de trabalho: C++ para desktop)
- CMake 3.28+
- OBS Studio 33.0.1 (baixado automaticamente via `buildspec.json`)

## Comandos

```powershell
cmake -S . -B build_x64 --preset windows-x64
cmake --build build_x64 --config RelWithDebInfo
```

## Dependências

Baixadas automaticamente no primeiro build via `cmake/common/buildspec_common.cmake`:

- `obs-deps` (prebuilt)
- `obs-studio` (fontes, versão 33.0.1)

As hashes SHA-256 estão em `buildspec.json`. Se o build falhar com "HASH mismatch", atualizar as hashes para as versões oficiais do OBS 33.0.1.

## Versão do plugin

Definida em `buildspec.json` (`version`) e refletida em `PLUGIN_VERSION`.
