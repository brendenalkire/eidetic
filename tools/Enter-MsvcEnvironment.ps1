# SPDX-License-Identifier: MIT
<#
.SYNOPSIS
Applies the MSVC x64 developer environment to the current PowerShell session.

.DESCRIPTION
This script is the only way the build obtains the MSVC environment, locally
and in CI. It locates Visual Studio 2022 or Visual Studio 2026 with the x64 C++
build tools through vswhere.exe (tasking decision K04, amended by A02), runs
vcvars64.bat, and copies every environment variable that vcvars64.bat adds or
changes.

Without -ExportToGitHubEnv, the variables are set in the current process, so
that the cmake, ctest, and clang-tidy commands that follow find cl.exe and the
Windows SDK. With -ExportToGitHubEnv, the variables are appended to the file
named by GITHUB_ENV instead, so that later GitHub Actions steps receive them.
That switch is the only difference between the local and CI paths.

.EXAMPLE
. tools\Enter-MsvcEnvironment.ps1
#>
[CmdletBinding()]
param(
    [switch] $ExportToGitHubEnv
)

# The body runs in a child scope, so that dot-sourcing this script does not
# change the caller's $ErrorActionPreference. Environment variables are
# process-wide, so the child scope still sets them for the caller.
& {
$ErrorActionPreference = 'Stop'

$installerDirectory = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer'
$vswhere = Join-Path $installerDirectory 'vswhere.exe'
if (-not (Test-Path -LiteralPath $vswhere)) {
    throw "vswhere.exe not found at $vswhere; install Visual Studio 2022 or 2026 with the C++ desktop workload."
}

$installationPath = & $vswhere -latest -products * -version '[17.0,19.0)' `
    -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 `
    -property installationPath
if (-not $installationPath) {
    throw 'No Visual Studio 2022 or 2026 installation with the x64 C++ build tools was found.'
}

$vcvars = Join-Path $installationPath 'VC\Auxiliary\Build\vcvars64.bat'
if (-not (Test-Path -LiteralPath $vcvars)) {
    throw "vcvars64.bat not found at $vcvars"
}

$before = @{}
Get-ChildItem Env: | ForEach-Object { $before[$_.Name] = $_.Value }

# vcvars64.bat looks for vswhere.exe on PATH, so the Installer directory is
# prepended for the cmd.exe child process.
$lines = & cmd.exe /d /c "set `"PATH=$installerDirectory;%PATH%`" && `"$vcvars`" >nul && set"
if ($LASTEXITCODE -ne 0) {
    throw "vcvars64.bat failed with exit code $LASTEXITCODE"
}

$changed = [ordered]@{}
foreach ($line in $lines) {
    $separator = $line.IndexOf('=')
    if ($separator -le 0) {
        continue
    }
    $name = $line.Substring(0, $separator)
    $value = $line.Substring($separator + 1)
    if (-not $before.ContainsKey($name) -or $before[$name] -ne $value) {
        $changed[$name] = $value
    }
}

if ($ExportToGitHubEnv) {
    if (-not $env:GITHUB_ENV) {
        throw '-ExportToGitHubEnv requires the GITHUB_ENV environment variable.'
    }
    $utf8 = New-Object System.Text.UTF8Encoding($false)
    foreach ($name in $changed.Keys) {
        [System.IO.File]::AppendAllText($env:GITHUB_ENV, "$name=$($changed[$name])`n", $utf8)
    }
} else {
    foreach ($name in $changed.Keys) {
        Set-Item -LiteralPath "Env:$name" -Value $changed[$name]
    }
}

Write-Host "MSVC environment from $installationPath ($($changed.Count) variables applied)"
}
