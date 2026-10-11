# pre-commit hook: runs cppcheck over the staged .cpp files
param([Parameter(ValueFromRemainingArguments = $true)][string[]]$Files)

$root = Split-Path $PSScriptRoot -Parent

$cppcheck = (Get-Command cppcheck -ErrorAction SilentlyContinue).Source
if (-not $cppcheck)
{
    $cppcheck = "$env:ProgramFiles\Cppcheck\cppcheck.exe"
}

if (-not (Test-Path $cppcheck))
{
    Write-Error "cppcheck not found (winget install Cppcheck.Cppcheck)"
    exit 1
}

if (-not $Files)
{
    exit 0
}

& $cppcheck --std=c++20 --language=c++ `
    --enable=warning,performance,portability `
    --inline-suppr --suppressions-list="$root\.cppcheck-suppress" `
    --error-exitcode=1 --quiet -j $([Environment]::ProcessorCount) `
    -I "$root\include" -I "$root\src" `
    --template="{file}:{line}: {severity}/{id}: {message}" `
    $Files

exit $LASTEXITCODE
