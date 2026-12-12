[CmdletBinding()]
param(
    [ValidateSet('Debug', 'Release')]
    [string] $Configuration = 'Release',
    [string] $Prefix = 'C:\msys64\clang64',
    [string] $MediaDir,
    [switch] $Test,
    [switch] $TestsOnly
)

$ErrorActionPreference = 'Stop'
$root = Split-Path $PSScriptRoot -Parent
$build = Join-Path $root "build\win-$($Configuration.ToLowerInvariant())"
$oldPath = $env:Path
$oldPkg = $env:PKG_CONFIG_PATH
try {
    $env:Path = "$Prefix\bin;$oldPath"
    $env:PKG_CONFIG_PATH = "$Prefix\lib\pkgconfig"
    if ($MediaDir) { $MediaDir = (Resolve-Path -LiteralPath $MediaDir).Path }
    cmake -S $root -B $build -G Ninja "-DCMAKE_BUILD_TYPE=$Configuration" -DCMAKE_C_COMPILER=clang -DCMAKE_CXX_COMPILER=clang++ -DCMAKE_ASM_COMPILER=clang "-DDR_TEST_DATA_DIR=$MediaDir"
    if ($LASTEXITCODE) { throw 'Configuration failed' }
    $targets = @()
    if ($TestsOnly) {
        $targets = @('--target', 'test_transport', 'test_compat', 'test_asm_compat', 'test_vfs',
                     'dr-sdl3-smoke', 'test_sdl_audio', 'test_sdl_ux')
    }
    if ($TestsOnly -and $MediaDir) { $targets += 'test_sdl_smacker' }
    cmake --build $build --parallel @targets
    if ($LASTEXITCODE) { throw 'Build failed' }
    if ($Test -or $TestsOnly) {
        ctest --test-dir $build --output-on-failure --timeout 60
        if ($LASTEXITCODE) { throw 'Tests failed' }
    }
} finally {
    $env:Path = $oldPath
    $env:PKG_CONFIG_PATH = $oldPkg
}
