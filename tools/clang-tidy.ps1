# pre-commit hook: runs the VS-bundled clang-tidy over the staged .cpp files
param([Parameter(ValueFromRemainingArguments = $true)][string[]]$Files)

$root = Split-Path $PSScriptRoot -Parent
$db = Join-Path $root "bin\compile_commands.json"

if (-not (Test-Path $db))
{
    Write-Warning "clang-tidy skipped: $db not found (configure the build first)"
    exit 0
}

$vswhere = "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe"
$vs = & $vswhere -latest -products * -property installationPath
$tidy = Join-Path $vs "VC\Tools\Llvm\x64\bin\clang-tidy.exe"

if (-not (Test-Path $tidy))
{
    Write-Error "clang-tidy not found at $tidy (install the 'C++ Clang tools for Windows' VS component)"
    exit 1
}

# Only files that are part of the build can be checked
$known = (Get-Content $db -Raw | ConvertFrom-Json) | ForEach-Object { [IO.Path]::GetFullPath($_.file) }
$targets = $Files | ForEach-Object { [IO.Path]::GetFullPath((Join-Path $root $_)) } | Where-Object { $known -contains $_ }

if (-not $targets)
{
    exit 0
}

$jobs = foreach ($f in $targets)
{
    while ((Get-Job -State Running).Count -ge [Environment]::ProcessorCount)
    {
        Start-Sleep -Milliseconds 100
    }

    Start-Job -ArgumentList $tidy, $db, $f -ScriptBlock {
        param($tidy, $db, $f)
        $out = & $tidy -p (Split-Path $db) --quiet $f 2>$null
        [pscustomobject]@{ File = $f; Output = $out; Failed = ($out -match ': (warning|error):') }
    }
}

$results = $jobs | Wait-Job | Receive-Job
$jobs | Remove-Job

$failed = $false
foreach ($r in $results)
{
    if ($r.Failed)
    {
        $r.Output | Write-Output
        $failed = $true
    }
}

if ($failed) { exit 1 }
exit 0
