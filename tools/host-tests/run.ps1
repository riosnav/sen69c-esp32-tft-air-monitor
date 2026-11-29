# SPDX-License-Identifier: GPL-3.0-or-later

# .SYNOPSIS
# Builds and runs the firmware's unit tests on Windows.
#
# .DESCRIPTION
# Compiles test/test_core/test_main.cpp and the hardware-independent libraries
# in lib/ with Visual Studio's C++ tools (MSVC, CMake and Ninja, from the
# "Desktop development with C++" workload) and runs the resulting test binary.
#
# .PARAMETER BuildDir
# Where to build: by default %LOCALAPPDATA%\sen69c-air-monitor\host-tests,
# outside the project, which may be in a synced folder.
#
# .EXAMPLE
# tools\host-tests\run.ps1
#
# .EXAMPLE
# tools\host-tests\run.ps1 -BuildDir C:\build\host-tests
param(
  [string]$BuildDir = (Join-Path $env:LOCALAPPDATA 'sen69c-air-monitor\host-tests')
)
$ErrorActionPreference = 'Stop'

# The newest Visual Studio with the C++ tools.
$vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
$vs = & $vswhere -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
if (-not $vs) { throw 'No Visual Studio with the C++ tools found.' }

# Puts cl, cmake and ninja on the PATH, for this session only. Visual Studio's
# own setup script looks for vswhere on the PATH too.
$env:Path = "$(Split-Path $vswhere);$env:Path"
Import-Module (Join-Path $vs 'Common7\Tools\Microsoft.VisualStudio.DevShell.dll')
Enter-VsDevShell -VsInstallPath $vs -SkipAutomaticLocation -DevCmdArguments '-arch=x64 -host_arch=x64' | Out-Null

# A failing program doesn't stop the script, as a failing cmdlet does: check
# each exit code.
cmake -S $PSScriptRoot -B $BuildDir -G Ninja -DCMAKE_BUILD_TYPE=Release
if ($LASTEXITCODE) { exit $LASTEXITCODE }
cmake --build $BuildDir
if ($LASTEXITCODE) { exit $LASTEXITCODE }

$exe = Join-Path $BuildDir 'host-tests.exe'
& $exe
exit $LASTEXITCODE
