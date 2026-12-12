[CmdletBinding()]
param(
    [string] $Prefix = 'C:\msys64\clang64',
    [string] $Compiler = "$env:LOCALAPPDATA\Programs\Inno Setup 6\ISCC.exe",
    [ValidatePattern('^\d+\.\d+\.\d+$')][string] $Version = '0.1.2',
    [switch] $ZipOnly
)

$ErrorActionPreference = 'Stop'
$root = Split-Path $PSScriptRoot -Parent
& "$PSScriptRoot\build_windows.ps1" -Prefix $Prefix -Test
$dist = New-Item -ItemType Directory -Force -Path "$root\build\dist"
# Use a fresh tree each time. Never pick up a developer profile or game data.
$stage = New-Item -ItemType Directory -Path "$root\build\stage-$([guid]::NewGuid())"
& "$Prefix\bin\cmake.exe" --install "$root\build\win-release" --prefix $stage.FullName
if ($LASTEXITCODE) { throw 'CMake staging failed' }

$runtime = @('SDL3.dll','SDL3_net.dll','libiconv-2.dll','libminiupnpc.dll',
             'libc++.dll','libvorbisfile-3.dll','libvorbis-0.dll','libogg-0.dll')
foreach ($name in $runtime) {
    Copy-Item -LiteralPath "$Prefix\bin\$name" -Destination $stage
}
foreach ($name in 'SDL3','SDL3_net','libiconv','libogg','libc++-runtime','miniupnpc') {
    Copy-Item -LiteralPath "$Prefix\share\licenses\$name" -Destination "$stage\notices" -Recurse
}

$allowed = $runtime + @('darkreign.exe','libdr_smacker.dll','README-Install.txt','notices')
foreach ($item in Get-ChildItem -LiteralPath $stage -Force) {
    if ($item.Name -notin $allowed) { throw "Unexpected file in package $item" }
    if ($item.Extension -in '.exe','.dll') {
        $binary = [Text.Encoding]::ASCII.GetString([IO.File]::ReadAllBytes($item.FullName))
        if ($binary.Contains($root) -or $binary.Contains($root.Replace('\', '/'))) {
            throw "Local source path in $item"
        }
        $imports = & "$Prefix\bin\llvm-objdump.exe" -p $item.FullName
        if ($LASTEXITCODE) { throw "Cannot inspect $item" }
        foreach ($line in $imports) {
            if ($line -cmatch 'DLL Name: (\S+)') {
                $dll = $Matches[1]
                if ($dll -notin $allowed -and $dll -notlike 'api-ms-win-*' -and
                    !(Test-Path -LiteralPath "$env:SystemRoot\System32\$dll")) {
                    throw "Missing dependency $dll for $item"
                }
            }
        }
    }
}
foreach ($file in Get-ChildItem -LiteralPath "$stage\notices" -Recurse -File) {
    if ($file.Name -notin 'COPYING','COPYING.LIB','LICENSE.txt','LICENSE','README',
        'vorbis-COPYING.txt','smacker.c','smacker.h','smk_malloc.h') {
        throw "Unexpected notice $file"
    }
}
$zip = "$dist\DarkReign-Modernized-Windows-x64.zip"
Compress-Archive -Path "$stage\*" -DestinationPath $zip -Force
if (!$ZipOnly) {
    & $Compiler /Qp "/DStage=$stage" "/DVersion=$Version" "/O$dist" "$root\packaging\windows\setup.iss"
    if ($LASTEXITCODE) { throw 'Inno Setup failed' }
}
Write-Output "Staged $stage"
Write-Output "Packages in $dist"
