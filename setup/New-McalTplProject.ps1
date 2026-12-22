<#
.SYNOPSIS
    Generates the mcal_tpl SEGGER Embedded Studio project from the sources in this repository.

.DESCRIPTION
    Reads setup\mcal_tpl.emProject.in, fills in the repository location and the Linaro
    toolchain path, checks that every source file listed in the project exists, and writes
    <OutDir>\mcal_tpl.emProject. Open that file in SEGGER Embedded Studio and build (Debug).

    The project compiles with the external Linaro GCC 7.5 (arm-linux-gnueabi); SEGGER's own
    compiler is not used.

.PARAMETER Toolchain
    Folder of the unpacked Linaro toolchain, i.e. the folder that contains bin\ and lib\:
    ...\gcc-linaro-7.5.0-2019.12-i686-mingw32_arm-linux-gnueabi

.PARAMETER OutDir
    Folder for the generated project. Default: <repo>\segger

.PARAMETER Force
    Overwrite an existing mcal_tpl.emProject in OutDir.

.PARAMETER Build
    After generating, build the Debug configuration with SEGGER's command-line builder (emBuild.exe).

.PARAMETER SesDir
    SEGGER Embedded Studio install folder (only used with -Build). Default: newest
    "SEGGER Embedded Studio*" folder under Program Files\SEGGER.

.EXAMPLE
    powershell -ExecutionPolicy Bypass -File setup\New-McalTplProject.ps1 -Toolchain "C:\tools\gcc-linaro-7.5.0-2019.12-i686-mingw32_arm-linux-gnueabi"
#>
[CmdletBinding()]
param(
    [Parameter(Mandatory = $true)]
    [string]$Toolchain,

    [string]$OutDir,

    [switch]$Force,

    [switch]$Build,

    [string]$SesDir
)

$ErrorActionPreference = 'Stop'

function Write-Step([string]$Text) { Write-Host "==> $Text" -ForegroundColor Cyan }
function Stop-WithError([string]$Text) { Write-Host "ERROR: $Text" -ForegroundColor Red; exit 1 }
function ConvertTo-SlashPath([string]$Path) { return ($Path -replace '\\', '/').TrimEnd('/') }
function ConvertTo-XmlValue([string]$Text) { return [System.Security.SecurityElement]::Escape($Text) }

$ProjectName  = 'mcal_tpl'
$RepoRoot     = (Resolve-Path (Join-Path $PSScriptRoot '..')).Path
$TemplateFile = Join-Path $PSScriptRoot "$ProjectName.emProject.in"
if (-not $OutDir) { $OutDir = Join-Path $RepoRoot 'segger' }

# --- 1. Linaro toolchain ------------------------------------------------------------------
Write-Step "Checking Linaro toolchain: $Toolchain"
if (-not (Test-Path -LiteralPath $Toolchain -PathType Container)) {
    Stop-WithError "Toolchain folder not found: $Toolchain"
}
$Toolchain = (Resolve-Path -LiteralPath $Toolchain).Path
$required = @(
    'bin\arm-linux-gnueabi-gcc.exe',
    'bin\arm-linux-gnueabi-ld.exe',
    'bin\arm-linux-gnueabi-objcopy.exe',
    'lib\gcc\arm-linux-gnueabi\7.5.0\libgcc.a'
)
$missingTools = @($required | Where-Object { -not (Test-Path -LiteralPath (Join-Path $Toolchain $_)) })
if ($missingTools.Count -gt 0) {
    Stop-WithError ("Not a Linaro GCC 7.5.0 arm-linux-gnueabi folder. Missing:`n  " + ($missingTools -join "`n  ") +
                    "`nPass the folder that contains bin\ and lib\.")
}

# --- 2. Output folder and path from project to repository ---------------------------------
if (-not (Test-Path -LiteralPath $TemplateFile)) { Stop-WithError "Template not found: $TemplateFile" }
New-Item -ItemType Directory -Force -Path $OutDir | Out-Null
$OutDir = (Resolve-Path -LiteralPath $OutDir).Path
$ProjectFile = Join-Path $OutDir "$ProjectName.emProject"
if ((Test-Path -LiteralPath $ProjectFile) -and -not $Force) {
    Stop-WithError "$ProjectFile already exists. Use -Force to overwrite it."
}

$baseUri = New-Object System.Uri(($OutDir.TrimEnd('\') + '\'))
$repoUri = New-Object System.Uri(($RepoRoot.TrimEnd('\') + '\'))
$relUri  = $baseUri.MakeRelativeUri($repoUri)
if ($relUri.IsAbsoluteUri) {
    # Different drive: no relative path possible, use absolute paths.
    $repoForFiles = ConvertTo-SlashPath $RepoRoot
    $repoForDirs  = $repoForFiles
} else {
    $rel = ConvertTo-SlashPath ([System.Uri]::UnescapeDataString($relUri.ToString()))
    if ($rel -eq '') { $rel = '.' }
    $repoForFiles = $rel
    $repoForDirs  = '$(ProjectDir)/' + $rel
}

# --- 3. Fill in the template --------------------------------------------------------------
Write-Step "Generating $ProjectFile"
$text = [System.IO.File]::ReadAllText($TemplateFile)
$text = $text.Replace('{{REPO_DIR}}',  (ConvertTo-XmlValue $repoForDirs))
$text = $text.Replace('{{REPO}}',      (ConvertTo-XmlValue $repoForFiles))
$text = $text.Replace('{{TOOLCHAIN}}', (ConvertTo-XmlValue (ConvertTo-SlashPath $Toolchain)))
if ($text -match '\{\{[A-Z_]+\}\}') { Stop-WithError "Unfilled placeholder in template: $($Matches[0])" }

# --- 4. Every source file in the project must exist ----------------------------------------
$fileNames = [regex]::Matches($text, 'file_name="([^"]+)"') | ForEach-Object { $_.Groups[1].Value }
$missingSrc = @()
foreach ($f in $fileNames) {
    $p = [System.Security.SecurityElement]::FromString("<x>$f</x>").Text   # undo XML escaping
    if (-not [System.IO.Path]::IsPathRooted($p)) { $p = Join-Path $OutDir $p }
    if (-not (Test-Path -LiteralPath $p -PathType Leaf)) { $missingSrc += $f }
}
if ($missingSrc.Count -gt 0) {
    Stop-WithError ("$($missingSrc.Count) source file(s) missing from the repository:`n  " + ($missingSrc -join "`n  "))
}
Write-Host "    $($fileNames.Count) source files found"

[System.IO.File]::WriteAllText($ProjectFile, $text, (New-Object System.Text.UTF8Encoding($false)))

# Keep the generated project and build output out of git when OutDir is inside the repository.
if ($OutDir.StartsWith($RepoRoot.TrimEnd('\') + '\', [System.StringComparison]::OrdinalIgnoreCase)) {
    [System.IO.File]::WriteAllText((Join-Path $OutDir '.gitignore'), "*`n")
}

# --- 5. Optional command-line build -------------------------------------------------------
if ($Build) {
    if (-not $SesDir) {
        $candidates = @()
        foreach ($pf in @($env:ProgramFiles, ${env:ProgramFiles(x86)})) {
            if ($pf -and (Test-Path (Join-Path $pf 'SEGGER'))) {
                $candidates += Get-ChildItem -Path (Join-Path $pf 'SEGGER') -Directory -Filter 'SEGGER Embedded Studio*'
            }
        }
        if ($candidates.Count -eq 0) { Stop-WithError 'SEGGER Embedded Studio not found. Pass -SesDir.' }
        $SesDir = ($candidates | Sort-Object Name -Descending | Select-Object -First 1).FullName
    }
    $emBuild = Join-Path $SesDir 'bin\emBuild.exe'
    if (-not (Test-Path -LiteralPath $emBuild)) { Stop-WithError "emBuild.exe not found: $emBuild" }

    Write-Step "Building Debug with $emBuild"
    & $emBuild -config Debug -rebuild -nostderr $ProjectFile
    if ($LASTEXITCODE -ne 0) { Stop-WithError "Build failed (emBuild exit code $LASTEXITCODE)." }
    $bin = Join-Path $OutDir "Output\Debug\Exe\$ProjectName.bin"
    if (-not (Test-Path -LiteralPath $bin)) { Stop-WithError "Build finished but $bin was not created." }
    Write-Step "Built $bin ($((Get-Item -LiteralPath $bin).Length) bytes)"
}

Write-Host ''
Write-Host "Done. Open this file in SEGGER Embedded Studio and build the Debug configuration:" -ForegroundColor Green
Write-Host "    $ProjectFile"
Write-Host "Output: $(Join-Path $OutDir "Output\Debug\Exe\$ProjectName.bin")"
