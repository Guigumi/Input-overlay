$ErrorActionPreference = "Stop"

$root = Split-Path -Parent $MyInvocation.MyCommand.Path
$buildDir = Join-Path $root "build_x64"

# Configurar CMake se o build directory não existir
if (!(Test-Path -LiteralPath (Join-Path $buildDir "CMakeCache.txt"))) {
    Write-Host "Configuring CMake..."
    & cmake -S $root -B $buildDir --preset windows-x64
    if ($LASTEXITCODE -ne 0) {
        throw "CMake configure failed with exit code $LASTEXITCODE"
    }
}

# Compilar com CMake (não MSBuild direto no .sln)
Write-Host "Building..."
& cmake --build $buildDir --config RelWithDebInfo
if ($LASTEXITCODE -ne 0) {
    throw "Build failed with exit code $LASTEXITCODE"
}

# Rodar testes
$tests = @(
    "build_x64\tests\RelWithDebInfo\test_keyboard_layout.exe",
    "build_x64\tests\RelWithDebInfo\test_keyboard_keys.exe",
    "build_x64\tests\RelWithDebInfo\test_mouse_click.exe",
    "build_x64\tests\RelWithDebInfo\test_mouse_trail.exe"
)
$obsTestBin = "C:\Program Files\obs-studio\bin\64bit"
if (!(Test-Path -LiteralPath $obsTestBin)) {
    Write-Warning "OBS test binary directory not found: $obsTestBin - skipping tests"
} else {
    $env:Path = "$obsTestBin;$env:Path"
    foreach ($test in $tests) {
        $testPath = Join-Path $root $test
        if (!(Test-Path -LiteralPath $testPath)) {
            throw "Test executable not found: $testPath"
        }
        Write-Host "Running test: $test"
        & $testPath
        if ($LASTEXITCODE -ne 0) {
            throw "Test failed: $test"
        }
    }
}

# Gerar instalador com Inno Setup
$isccCandidates = @(
    "C:\Program Files (x86)\Inno Setup 6\ISCC.exe",
    "C:\Program Files\Inno Setup 6\ISCC.exe",
    "$env:LOCALAPPDATA\Programs\Inno Setup 6\ISCC.exe"
)
$iscc = $isccCandidates | Where-Object { Test-Path -LiteralPath $_ } | Select-Object -First 1

if (!$iscc) {
    Write-Warning "Inno Setup not found - skipping installer creation"
} else {
    $installer = Join-Path $root "installer.iss"
    & $iscc $installer
    if ($LASTEXITCODE -ne 0) {
        throw "Installer build failed with exit code $LASTEXITCODE"
    }
    Write-Host "Installer created: $(Join-Path $root 'release\Input-overlay_v1.1.1_Setup.exe')"
}

Write-Host "Build-release completed successfully."
