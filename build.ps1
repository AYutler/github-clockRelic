# 《时钟拾遗》Windows 构建脚本
# 用法：在项目根目录执行  powershell -ExecutionPolicy Bypass -File .\build.ps1

$ErrorActionPreference = "Stop"

$root = Split-Path -Parent $MyInvocation.MyCommand.Path
$src = Join-Path $root "src"
$outDir = Join-Path $root "build"
$out = Join-Path $outDir "clock_relic.exe"

New-Item -ItemType Directory -Force -Path $outDir | Out-Null
New-Item -ItemType Directory -Force -Path (Join-Path $root "sample_data") | Out-Null

$sources = Get-ChildItem -Path $src -Recurse -Filter *.cpp | ForEach-Object { $_.FullName }

$includes = @(
    "-I", $src,
    "-I", (Join-Path $src "core"),
    "-I", (Join-Path $src "model"),
    "-I", (Join-Path $src "battle"),
    "-I", (Join-Path $src "game"),
    "-I", (Join-Path $src "ui"),
    "-I", (Join-Path $src "data"),
    "-I", (Join-Path $src "tests")
)

Write-Host "Compiling $($sources.Count) source files..."
g++ -std=c++11 -O2 -Wall -Wextra -static-libgcc -static-libstdc++ `
    -finput-charset=UTF-8 -fexec-charset=UTF-8 `
    @includes @sources -o $out

if ($LASTEXITCODE -ne 0) {
    Write-Host "Build failed." -ForegroundColor Red
    exit $LASTEXITCODE
}

Write-Host "Build succeeded: $out" -ForegroundColor Green
