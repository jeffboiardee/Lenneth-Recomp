<#
Build valkyrie_game on Windows 11 (x64) and run it in a window. The Windows counterpart of play.sh.

  .\play.ps1                    build, then open the game window
  .\play.ps1 -NoBuild           skip the build and run the last build
  .\play.ps1 -BuildOnly         build without running
  .\play.ps1 -Aspect 21:9       picture shape for this run: auto, 4:3, 16:10, 16:9, 21:9 or 32:9
  .\play.ps1 -Resolution 1440   internal resolution for this run (720-2160; default 1080)
  .\play.ps1 -Headless          run without a window (600 frames, writes matching\loop\work\run\out.ppm)

If scripts are blocked: powershell -ExecutionPolicy Bypass -File play.ps1
Needs MSYS2 (C:\msys64, or set MSYS2_ROOT) with the CLANG64 packages listed in README.md. ANGLE is downloaded into
native_port\build\win-deps on the first build. Saves: %APPDATA%\ValkyrieProfileRecomp (or VALKYRIE_SAVE_DIR).
Environment variables pass through, e.g. $env:VALKYRIE_INPUT = '700:tap:720,408'
#>
param(
    [switch]$NoBuild,
    [switch]$BuildOnly,
    [switch]$Headless,
    [string]$Aspect,
    [string]$Resolution
)
$ErrorActionPreference = 'Stop'
# Changes to the environment last for this run only, also when called from an open PowerShell window.
$saved = @{}
foreach ($n in 'PATH', 'MSYS2_ROOT', 'VALKYRIE_FRAMES', 'VALKYRIE_DUMP_PPM') { $saved[$n] = [Environment]::GetEnvironmentVariable($n) }
$code = 0
try {

$root = $PSScriptRoot
$port = Join-Path $root 'native_port'
$buildDir = Join-Path $port 'build\windows-x64'
$runDir = Join-Path $root 'matching\loop\work\run'
$exe = Join-Path $buildDir 'valkyrie_game.exe'

if (-not $env:MSYS2_ROOT) { $env:MSYS2_ROOT = 'C:/msys64' }
$env:MSYS2_ROOT = $env:MSYS2_ROOT -replace '\\', '/'
$tools = Join-Path $env:MSYS2_ROOT 'clang64\bin'
if (-not (Test-Path (Join-Path $tools 'clang++.exe'))) {
    throw "No CLANG64 toolchain in $tools. Install MSYS2 and the packages listed in README.md, or set MSYS2_ROOT."
}
$env:PATH = "$tools;$env:PATH"

if (-not $NoBuild) {
    & (Join-Path $tools 'python3.exe') (Join-Path $port 'win\fetch_angle.py') (Join-Path $port 'build\win-deps')
    if ($LASTEXITCODE -ne 0) { throw 'Could not get ANGLE.' }

    # The linker cannot replace the program while it runs.
    $running = Get-Process valkyrie_game -ErrorAction SilentlyContinue | Where-Object { $_.Path -eq $exe }
    if ($running) { throw "The game is still running (process $($running.Id -join ', ')). Close it and build again." }

    $log = Join-Path $root 'matching\loop\work\build.log'
    New-Item -ItemType Directory -Force (Split-Path $log) | Out-Null
    Write-Host 'building valkyrie_game... (the first build takes several minutes)'
    Push-Location $port
    try {
        # Configuring also refreshes the translated copy of the sources. cmd keeps stderr out of PowerShell's error stream.
        cmd /c "cmake --preset windows-x64 > `"$log`" 2>&1 && cmake --build --preset windows-x64 --target valkyrie_game >> `"$log`" 2>&1"
        $ok = $LASTEXITCODE -eq 0
    } finally { Pop-Location }
    if (-not $ok) {
        Select-String -Path $log -Pattern 'error:|CMake Error|undefined symbol' | Select-Object -First 20 | ForEach-Object { Write-Host $_.Line }
        throw "BUILD FAILED (full log: $log)"
    }
    Write-Host "build ok: $exe"
}
if ($BuildOnly) { return }
if (-not (Test-Path $exe)) { throw "Not built yet: $exe" }

New-Item -ItemType Directory -Force $runDir | Out-Null
$gameArgs = @()
if ($Aspect) { $gameArgs += @('--aspect', $Aspect) }
if ($Resolution) { $gameArgs += @('--resolution', $Resolution) }
if ($Headless) {
    if (-not $env:VALKYRIE_FRAMES) { $env:VALKYRIE_FRAMES = '600' }
    if (-not $env:VALKYRIE_DUMP_PPM) { $env:VALKYRIE_DUMP_PPM = Join-Path $runDir 'out.ppm' }
} else {
    $gameArgs += '--window'
}
# The game prints its log on stderr, which must not stop the script.
$ErrorActionPreference = 'Continue'
Push-Location $runDir
try { & $exe @gameArgs } finally { Pop-Location }
$code = $LASTEXITCODE

} finally {
    foreach ($n in $saved.Keys) { [Environment]::SetEnvironmentVariable($n, $saved[$n]) }
}
exit $code
