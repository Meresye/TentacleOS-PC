# Copyright (c) 2025 HIGH CODE LLC
#
# TentacleOS is free software: you can redistribute it and/or modify
# it under the terms of the GNU General Public License as published by
# the Free Software Foundation, either version 3 of the License, or
# (at your option) any later version.
#
# TentacleOS is distributed in the hope that it will be useful,
# but WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
# GNU General Public License for more details.
#
# You should have received a copy of the GNU General Public License
# along with TentacleOS. If not, see <https://www.gnu.org/licenses/>.

param([string]$MsysRoot = "C:\msys64")
$ErrorActionPreference = "Stop"
$repoRoot = (Resolve-Path (Join-Path $PSScriptRoot "..\..")).Path
$msysBin = Join-Path $MsysRoot "ucrt64\bin"
$requiredTools = @("cmake.exe", "gcc.exe", "g++.exe", "ninja.exe", "python.exe", "objdump.exe", "SDL2.dll")
foreach ($tool in $requiredTools) {
    if (-not (Test-Path (Join-Path $msysBin $tool))) { throw "Missing MSYS2 UCRT64 tool: $tool" }
}
$env:PATH = "$msysBin;$env:PATH"
$assetVenv = Join-Path $repoRoot "tools\png_to_bin\lvgl-env"
$nativePython = Get-Command python.exe -All | Where-Object {
    $_.Source -and $_.Source -notmatch "\\WindowsApps\\" -and $_.Source -notlike "$msysBin*"
} | Select-Object -First 1
if ($null -eq $nativePython -or -not (Test-Path $nativePython.Source)) {
    throw "Install a native Windows Python interpreter to build firmware assets."
}
$assetPython = Join-Path $assetVenv "Scripts\python.exe"
if (-not (Test-Path $assetPython)) {
    & $nativePython.Source -m venv --without-pip $assetVenv
    if ($LASTEXITCODE -ne 0) { throw "Creating the asset Python environment failed." }
}
$assetPackages = Join-Path $assetVenv "Lib\site-packages"
New-Item -ItemType Directory -Path $assetPackages -Force | Out-Null
& $nativePython.Source -m pip install --upgrade --target $assetPackages --only-binary=:all: numpy Pillow pypng -q
if ($LASTEXITCODE -ne 0) { throw "Installing binary asset conversion wheels failed." }
& $assetPython -c "import PIL, png, numpy"
if ($LASTEXITCODE -ne 0) { throw "Asset conversion Python packages are not importable." }
$env:HIGHBOY_ASSETS_PYTHON = $assetPython
$env:PYTHONPATH = Join-Path $repoRoot "tools\png_to_bin"
$env:HIGHBOY_ASSETS_LZ4_DLL = Join-Path $msysBin "liblz4.dll"
if (-not (Test-Path $env:HIGHBOY_ASSETS_LZ4_DLL)) { throw "MSYS2 LZ4 runtime DLL is missing." }
$firmwareAssets = Join-Path $repoRoot "firmware_p4\temp"
$buildDir = Join-Path $repoRoot "build\hle-windows-short"
$hleDir = Join-Path $repoRoot "tools\hle"
$converter = Join-Path $repoRoot "tools\png_to_bin\png_conversor_to_bin.ps1"
$env:HIGHBOY_ASSETS_OUTPUT = $firmwareAssets
Push-Location (Join-Path $repoRoot "firmware_p4")
try {
    & powershell.exe -NoProfile -ExecutionPolicy Bypass -File $converter
    if ($LASTEXITCODE -ne 0) { throw "LVGL asset conversion failed." }
} finally { Pop-Location }
if (-not (Test-Path $firmwareAssets) -or
    -not (Get-ChildItem $firmwareAssets -Recurse -Filter "*.bin" -File | Select-Object -First 1)) {
    throw "Converted LVGL firmware assets were not generated."
}
$stampPath = Join-Path $firmwareAssets ".hle_assets_stamp"
[IO.File]::WriteAllText($stampPath, "Preconverted by package_windows.ps1")
$prefixPath = ($MsysRoot -replace "\\", "/") + "/ucrt64"
$drive = @("R:", "S:", "T:", "U:", "V:", "W:", "X:", "Y:", "Z:") | Where-Object {
    $name = $_.TrimEnd(':')
    -not (Get-PSDrive -Name $name -ErrorAction SilentlyContinue)
} | Select-Object -First 1
if (-not $drive) { throw "No free drive letter is available for the short build path." }
& subst.exe $drive $repoRoot
if ($LASTEXITCODE -ne 0) { throw "Could not create the temporary short source path." }
$shortRoot = "$drive\"
try {
    $shortHleDir = Join-Path $shortRoot "tools\hle"
    $shortBuildDir = Join-Path $shortRoot "build\hle-windows-short"
    $cmakeArgs = @("-S", $shortHleDir, "-B", $shortBuildDir, "-G", "Ninja",
        "-DCMAKE_BUILD_TYPE=Release",
        "-DCMAKE_C_COMPILER=$(Join-Path $msysBin 'gcc.exe')",
        "-DCMAKE_CXX_COMPILER=$(Join-Path $msysBin 'g++.exe')",
        "-DCMAKE_PREFIX_PATH=$prefixPath",
        "-DHLE_BUILD_TESTS=OFF", "-DHLE_BUILD_INTERACTIVE=ON")
    & (Join-Path $msysBin "cmake.exe") @cmakeArgs
    if ($LASTEXITCODE -ne 0) { throw "CMake configuration failed." }
    & (Join-Path $msysBin "cmake.exe") --build $shortBuildDir --target hle_interactive --parallel 4
    if ($LASTEXITCODE -ne 0) { throw "Windows HLE build failed." }
} finally {
    & subst.exe $drive /D
}
$buildDir = Join-Path $repoRoot "build\hle-windows-short"
$exePath = Join-Path $buildDir "TentacleOS-PC-Preview.exe"
if (-not (Test-Path $exePath)) { throw "Built executable was not found." }
$releaseRoot = Join-Path $repoRoot "release"
$distName = "TentacleOS-PC-Preview-Windows-x64-v1.0.6"
$distDir = Join-Path $releaseRoot $distName
$zipPath = Join-Path $releaseRoot "$distName.zip"
if (-not (Test-Path $releaseRoot)) { New-Item -ItemType Directory -Path $releaseRoot | Out-Null }
if (Test-Path $distDir) {
    if (-not (Test-Path (Join-Path $distDir "LEIA-ME-Windows.md"))) { throw "Unknown release folder; refusing to replace." }
    Remove-Item -LiteralPath $distDir -Recurse -Force
}
New-Item -ItemType Directory -Path $distDir | Out-Null
Copy-Item -LiteralPath $exePath -Destination $distDir
Copy-Item -LiteralPath (Join-Path $repoRoot "LICENSE") -Destination $distDir
Copy-Item -LiteralPath (Join-Path $hleDir "LEIA-ME-Windows.md") -Destination $distDir
Copy-Item -LiteralPath $firmwareAssets -Destination (Join-Path $distDir "assets") -Recurse
$runtimeAssetStorage = Join-Path $distDir "assets\storage"
if (Test-Path -LiteralPath $runtimeAssetStorage) { Remove-Item -LiteralPath $runtimeAssetStorage -Recurse -Force }
$queue = [Collections.Generic.Queue[string]]::new()
$seen = [Collections.Generic.HashSet[string]]::new([StringComparer]::OrdinalIgnoreCase)
$queue.Enqueue($exePath)
$sdl3Runtime = Join-Path $msysBin "SDL3.dll"
if (-not (Test-Path $sdl3Runtime)) { throw "MSYS2 SDL3 runtime is missing." }
$sdl3PackagePath = Join-Path $distDir "SDL3.dll"
Copy-Item -LiteralPath $sdl3Runtime -Destination $sdl3PackagePath -Force
$queue.Enqueue($sdl3PackagePath)
$systemDlls = @("kernel32.dll","user32.dll","gdi32.dll","shell32.dll","advapi32.dll","ole32.dll","oleaut32.dll","comdlg32.dll",
    "winmm.dll","imm32.dll","version.dll","setupapi.dll","cfgmgr32.dll","secur32.dll","ws2_32.dll","bcrypt.dll","ntdll.dll",
    "msvcrt.dll","ucrtbase.dll","dwmapi.dll","opengl32.dll","glu32.dll","hid.dll","dinput8.dll","dxgi.dll")
while ($queue.Count -gt 0) {
    $current = $queue.Dequeue()
    if (-not $seen.Add($current)) { continue }
    $imports = & (Join-Path $msysBin "objdump.exe") -p $current 2>$null | Select-String "^\s+DLL Name:\s+(.+)$"
    foreach ($line in $imports) {
        $name = $line.Matches[0].Groups[1].Value.Trim()
        if ($systemDlls -contains $name -or $name.StartsWith("api-ms-win-") -or $name.StartsWith("ext-ms-win-")) { continue }
        $source = Join-Path $msysBin $name
        if (-not (Test-Path $source)) { $source = Join-Path (Join-Path $buildDir "_deps\lvgl-build") $name }
        if (-not (Test-Path $source)) { throw "Missing runtime dependency $name (needed by $current)." }
        $target = Join-Path $distDir $name
        if (-not (Test-Path $target)) { Copy-Item -LiteralPath $source -Destination $target }
        $queue.Enqueue($target)
    }
}
$sourceDir = Join-Path $distDir "Source\TentacleOS-main"
New-Item -ItemType Directory -Path $sourceDir -Force | Out-Null
$excludeDirs = @((Join-Path $repoRoot ".git"),(Join-Path $repoRoot "build"),(Join-Path $repoRoot "release"),
    (Join-Path $repoRoot "pc-preview"),(Join-Path $repoRoot "firmware_p4\temp"),(Join-Path $repoRoot "firmware_p4\assets\storage"),
    (Join-Path $repoRoot "firmware_c5\assets\storage"),(Join-Path $repoRoot "tools\app_sdk\keys"),
    (Join-Path $repoRoot "integration"),(Join-Path $repoRoot "tools\png_to_bin\lvgl-env"))
$copyArgs = @($repoRoot,$sourceDir,"/E","/R:1","/W:1","/NFL","/NDL","/NJH","/NJS","/XD") + $excludeDirs +
    @("/XF",(Join-Path $repoRoot "tools\png_to_bin\LVGLImage.py"),"AGENTS.md","*.key","*.psk","*.pem","*.p12","*.pfx","*.log","*.dmp","*.etl",".env")
& robocopy.exe @copyArgs
if ($LASTEXITCODE -ge 8 -or -not (Test-Path (Join-Path $sourceDir "tools\hle\src\main.cpp"))) {
    throw "Copy of corresponding source failed."
}
$smokeStdout = Join-Path $buildDir "boot-smoke.stdout.log"
$smokeStderr = Join-Path $buildDir "boot-smoke.stderr.log"
$env:SDL_VIDEODRIVER = "dummy"
Remove-Item -LiteralPath $smokeStdout,$smokeStderr -Force -ErrorAction SilentlyContinue
$smoke = Start-Process -FilePath (Join-Path $distDir "TentacleOS-PC-Preview.exe") -WorkingDirectory $distDir -PassThru -WindowStyle Hidden -RedirectStandardOutput $smokeStdout -RedirectStandardError $smokeStderr
Start-Sleep -Seconds 8
$smoke.Refresh()
$wasRunning = -not $smoke.HasExited
if ($wasRunning) { Stop-Process -Id $smoke.Id -Force; Wait-Process -Id $smoke.Id -ErrorAction SilentlyContinue }
$smoke.Refresh()
$smokeOutput = ""
if (Test-Path $smokeStdout) { $smokeOutput += [IO.File]::ReadAllText($smokeStdout) }
if (Test-Path $smokeStderr) { $smokeOutput += [IO.File]::ReadAllText($smokeStderr) }
if ($smokeOutput -notmatch "TentacleOS booted successfully") { throw "Firmware boot smoke check failed. $smokeOutput" }
if (-not $wasRunning -and $smoke.ExitCode -ne 0) { throw "HLE boot smoke preview exited with code $($smoke.ExitCode)." }
Remove-Item Env:SDL_VIDEODRIVER -ErrorAction SilentlyContinue
$candidate = Join-Path $releaseRoot "$distName.candidate.zip"
if (Test-Path $candidate) { Remove-Item -LiteralPath $candidate -Force }
Compress-Archive -LiteralPath $distDir -DestinationPath $candidate -CompressionLevel Optimal
Add-Type -AssemblyName System.IO.Compression.FileSystem
$zip = [IO.Compression.ZipFile]::OpenRead($candidate)
try {
    $entries = @($zip.Entries | ForEach-Object FullName)
    foreach ($entry in @("$distName/TentacleOS-PC-Preview.exe","$distName/LEIA-ME-Windows.md",
        "$distName/Source/TentacleOS-main/tools/hle/src/main.cpp")) {
        if ($entries -notcontains $entry) { throw "Archive is missing $entry." }
    }
    if (-not ($entries | Where-Object { $_.StartsWith("$distName/assets/") } | Select-Object -First 1)) {
        throw "Archive has no firmware assets."
    }
} finally { $zip.Dispose() }
Move-Item -LiteralPath $candidate -Destination $zipPath -Force
$obsoleteZip = Join-Path $releaseRoot "TentacleOS-PC-Preview-v1.0.0.zip"
if (Test-Path $obsoleteZip) {
    $oldArchive = [IO.Compression.ZipFile]::OpenRead($obsoleteZip)
    try { if (-not ($oldArchive.Entries | Where-Object FullName -eq "pc-preview/index.html" | Select-Object -First 1)) { throw "Unrecognized previous archive; refusing removal." } }
    finally { $oldArchive.Dispose() }
    Remove-Item -LiteralPath $obsoleteZip -Force
}
$oldPreview = Join-Path $repoRoot "pc-preview"
if (Test-Path $oldPreview) {
    $index = Join-Path $oldPreview "index.html"
    if (-not (Test-Path $index) -or (Get-Item $index).Length -ne 28379 -or
        -not (Test-Path (Join-Path $oldPreview "Iniciar-preview.cmd"))) { throw "Unrecognized previous preview; refusing removal." }
    Remove-Item -LiteralPath $oldPreview -Recurse -Force
}
Write-Output "Built original-firmware HLE preview: $zipPath"
Write-Output "Executable: $(Join-Path $distDir 'TentacleOS-PC-Preview.exe')"
Write-Output "Firmware boot smoke check passed; hardware functions are inert."

