# Input Overlay GG - Empacotamento para lançamento (zip, sem executável)
#
# Gera um arquivo .zip contendo a DLL e os assets, pronto para o usuário
# descompactar manualmente na pasta de plugins do OBS.
#
# Não gera nenhum .exe, então não há assinatura binária que acione o
# Windows Defender / SmartScreen.
#
# Uso (PowerShell):
#   .\package.ps1
#
# O zip será criado em: release\Input_overlay_gg_v1.1.1.zip

[CmdletBinding()]
param(
    [Parameter(Mandatory = $false)]
    [string]$Version = "1.1.1",

    [Parameter(Mandatory = $false)]
    [string]$BuildDir = "build_x64\RelWithDebInfo"
)

$ErrorActionPreference = "Stop"

$scriptDir = Split-Path -Parent $MyInvocation.MyCommand.Path
$dllName = "mouse-overlay-gg.dll"
$buildDll = Join-Path $scriptDir "$BuildDir\$dllName"
$dataDir = Join-Path $scriptDir "data"

if (!(Test-Path -LiteralPath $buildDll)) {
    throw "DLL do plugin não encontrada: $buildDll`nCompile o projeto primeiro (cmake --build build_x64 --config RelWithDebInfo)."
}
if (!(Test-Path -LiteralPath $dataDir)) {
    throw "Pasta de assets não encontrada: $dataDir"
}

$releaseDir = Join-Path $scriptDir "release"
New-Item -ItemType Directory -Force -Path $releaseDir | Out-Null

$zipName = "Input_overlay_gg_v${Version}.zip"
$zipPath = Join-Path $releaseDir $zipName

# Remove zip anterior se existir.
if (Test-Path -LiteralPath $zipPath) {
    Remove-Item -LiteralPath $zipPath -Force
}

# Monta o conteúdo do zip em uma pasta temporária para manter a estrutura correta:
#   mouse-overlay-gg.dll
#   data/...
$stagingDir = Join-Path $env:TEMP "io gg package"
if (Test-Path -LiteralPath $stagingDir) {
    Remove-Item -LiteralPath $stagingDir -Recurse -Force
}
New-Item -ItemType Directory -Force -Path $stagingDir | Out-Null

Copy-Item -Path $buildDll -Destination (Join-Path $stagingDir $dllName) -Force
Copy-Item -Path $dataDir -Destination (Join-Path $stagingDir "data") -Recurse -Force

Compress-Archive -Path (Join-Path $stagingDir "*") -DestinationPath $zipPath -Force

Remove-Item -LiteralPath $stagingDir -Recurse -Force

Write-Host "Pacote criado: $zipPath"
Write-Host "`nInstruções para o usuário:"
Write-Host "  1. Feche o OBS Studio."
Write-Host "  2. Descompacte o zip em:"
Write-Host "     %PROGRAMDATA%\obs-studio\plugins\mouse-overlay-gg\"
Write-Host "     (criando a pasta se necessário)"
Write-Host "  3. Inicie o OBS e adicione as fontes 'Mouse' e 'Teclado' na cena."
