# Input Overlay GG - Instalação sem executável (evita SmartScreen do Windows)
#
# Copia a DLL do plugin e os assets para a nova pasta de plugins do OBS Studio 33:
#   %PROGRAMDATA%\obs-studio\plugins\mouse-overlay-gg\mouse-overlay-gg.dll
#   %PROGRAMDATA%\obs-studio\plugins\mouse-overlay-gg\data\...
#
# O OBS 33 mudou a localização dos plugins. A DLL agora fica direto na pasta do
# plugin (sem a subpasta bin\64bit). A localização antiga fica como "Legacy" e
# para de carregar no OBS 34.
#
# Não gera um instalador .exe, então não há assinatura binária que acione o
# Windows Defender / SmartScreen.
#
# Uso (PowerShell, como administrador):
#   .\install.ps1
#
# O caminho do OBS pode ser ajustado com -ObsDir.

[CmdletBinding()]
param(
    [Parameter(Mandatory = $false)]
    [string]$ObsDir = "${env:ProgramData}\obs-studio",

    [Parameter(Mandatory = $false)]
    [string]$PluginName = "mouse-overlay-gg"
)

$ErrorActionPreference = "Stop"

$scriptDir = Split-Path -Parent $MyInvocation.MyCommand.Path
$dllName = "${PluginName}.dll"
$buildDll = Join-Path $scriptDir "build_x64\RelWithDebInfo\${dllName}"
if (!(Test-Path -LiteralPath $buildDll)) {
    $buildDll = Join-Path $scriptDir "build_x64\Release\${dllName}"
}
$dataDir = Join-Path $scriptDir "data"

# Nova localização do OBS 33: DLL direto na pasta do plugin (não mais em bin\64bit).
$obsPluginDir = Join-Path $ObsDir "plugins\${PluginName}"

if (!(Test-Path -LiteralPath $buildDll)) {
    throw "DLL do plugin não encontrada: $buildDll`nCompile o projeto primeiro (cmake --build build_x64 --config RelWithDebInfo)."
}
if (!(Test-Path -LiteralPath $dataDir)) {
    throw "Pasta de assets não encontrada: $dataDir"
}

# Fecha o OBS se estiver rodando (os arquivos estão em uso).
$obsProcess = Get-Process -Name "obs64" -ErrorAction SilentlyContinue
if ($obsProcess) {
    Write-Warning "OBS Studio está em uso. Fechando para substituir os arquivos..."
    $obsProcess | Stop-Process -Force
    Start-Sleep -Seconds 2
}

# Cria a pasta de destino.
New-Item -ItemType Directory -Force -Path $obsPluginDir | Out-Null

# Copia a DLL direto na pasta do plugin (novo padrão do OBS 33).
$destDll = Join-Path $obsPluginDir $dllName
Copy-Item -Path $buildDll -Destination $destDll -Force
Write-Host "Instalado: $destDll"

# Copia os assets/locales dentro da pasta do plugin.
$destData = Join-Path $obsPluginDir "data"
Copy-Item -Path $dataDir -Destination $destData -Recurse -Force
Write-Host "Instalado: $destData"

Write-Host "`nConcluído. Inicie o OBS Studio e adicione as fontes 'Mouse' e 'Teclado' na cena."
