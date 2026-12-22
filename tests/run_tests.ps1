# 《时钟拾遗》自动化测试脚本
# 用法：powershell -ExecutionPolicy Bypass -File .\tests\run_tests.ps1

$ErrorActionPreference = "Stop"
try { [Console]::OutputEncoding = [System.Text.Encoding]::UTF8 } catch {}
$OutputEncoding = [System.Text.Encoding]::UTF8

$root = Split-Path -Parent (Split-Path -Parent $MyInvocation.MyCommand.Path)
$exe = Join-Path $root "build\clock_relic.exe"
$actual = Join-Path $root "tests\actual"
$inputs = Join-Path $root "tests\inputs"
$script:failures = 0

New-Item -ItemType Directory -Force -Path $actual | Out-Null

Write-Host "== 构建 =="
& (Join-Path $root "build.ps1")
if ($LASTEXITCODE -ne 0) {
    Write-Host "构建失败，测试中止。" -ForegroundColor Red
    exit 1
}

function Run-Args([string[]]$arguments, [string]$outName) {
    $outPath = Join-Path $actual $outName
    $argumentText = ($arguments | ForEach-Object { '"' + $_ + '"' }) -join ' '
    # 用 cmd 原始重定向，避免 PowerShell 按 ANSI/GBK 解码 UTF-8 中文后写坏日志。
    $command = '"{0}" {1} --no-color > "{2}" 2>&1' -f $exe, $argumentText, $outPath
    cmd.exe /c $command | Out-Null
    return $LASTEXITCODE
}

function Run-Input([string]$inputName, [string]$outName) {
    $inputPath = Join-Path $inputs $inputName
    $outPath = Join-Path $actual $outName
    $command = '"{0}" --no-clear --no-color < "{1}" > "{2}" 2>&1' -f $exe, $inputPath, $outPath
    cmd.exe /c $command | Out-Null
    return $LASTEXITCODE
}

function Assert-Exit([int]$code, [int]$expected, [string]$name) {
    if ($code -eq $expected) {
        Write-Host "[PASS] $name" -ForegroundColor Green
    } else {
        Write-Host "[FAIL] $name (exit=$code, expected=$expected)" -ForegroundColor Red
        $script:failures++
    }
}

function Assert-Contains([string]$fileName, [string]$needle, [string]$name) {
    $path = Join-Path $actual $fileName
    $text = Get-Content -Path $path -Raw -Encoding UTF8
    if ($text -and $text.Contains($needle)) {
        Write-Host "[PASS] $name" -ForegroundColor Green
    } else {
        Write-Host "[FAIL] $name (missing: $needle)" -ForegroundColor Red
        $script:failures++
    }
}

Write-Host "`n== 自测 =="
$code = Run-Args @("--selftest") "selftest.log"
Assert-Exit $code 0 "selftest 退出码为 0"
Assert-Contains "selftest.log" "SELFTEST PASS" "selftest 输出 PASS"
Assert-Contains "selftest.log" "通过 63/63 项" "全部 63 项自测通过"

Write-Host "`n== 自动战斗 =="
$code = Run-Args @("--battle", "1-1", "--seed", "42") "battle_1_1.log"
Assert-Exit $code 0 "1-1 自动战斗退出码为 0"
Assert-Contains "battle_1_1.log" "战斗结果：胜利" "1-1 自动战斗胜利"

$code = Run-Args @("--battle", "1-4", "--all", "--team", "AdlerAsas,Chen,DawnSpring", "--level", "10", "--seed", "3") "battle_1_4.log"
Assert-Exit $code 0 "1-4 自动战斗退出码为 0"
Assert-Contains "battle_1_4.log" "替死" "1-4 不死泉阴影触发替死"

$code = Run-Args @("--battle", "2-3", "--all", "--team", "AdlerAsas,Chen,DawnSpring", "--level", "12", "--seed", "5") "battle_2_3.log"
Assert-Exit $code 0 "2-3 自动战斗退出码为 0"
Assert-Contains "battle_2_3.log" "第二波" "2-3 出现第二波敌人"
Assert-Contains "battle_2_3.log" "战斗结果：胜利" "2-3 自动战斗胜利"

$code = Run-Args @("--battle", "3-4", "--all", "--team", "AdlerAsas,Winston,Sun", "--level", "20", "--seed", "9") "battle_3_4.log"
Assert-Exit $code 0 "3-4 自动战斗退出码为 0"
Assert-Contains "battle_3_4.log" "战斗结果：胜利" "3-4 自动战斗胜利"

Write-Host "`n== 交互流程 =="
$code = Run-Input "ui_new_game.txt" "ui_new_game.log"
Assert-Exit $code 0 "新游戏流程退出码为 0"
Assert-Contains "ui_new_game.log" "新游戏已创建" "新游戏创建成功"

$code = Run-Input "ui_locked.txt" "ui_locked.log"
Assert-Exit $code 0 "锁定关卡流程退出码为 0"
Assert-Contains "ui_locked.log" "该关卡尚未解锁" "未解锁关卡被拒绝"

$code = Run-Input "ui_ult_not_ready.txt" "ui_ult_not_ready.log"
Assert-Exit $code 0 "未充能大招流程退出码为 0"
Assert-Contains "ui_ult_not_ready.log" "大招尚未充能" "未充能大招被拒绝"

$code = Run-Input "ui_invalid_menu.txt" "ui_invalid_menu.log"
Assert-Exit $code 0 "非法菜单输入流程退出码为 0"
Assert-Contains "ui_invalid_menu.log" "输入无效" "非数字菜单输入被拒绝"

$code = Run-Input "ui_invalid_target.txt" "ui_invalid_target.log"
Assert-Exit $code 0 "非法目标输入流程退出码为 0"
Assert-Contains "ui_invalid_target.log" "目标编号无效" "越界目标被拒绝"

$code = Run-Input "ui_load_sample3.txt" "ui_load_sample3.log"
Assert-Exit $code 0 "读档流程退出码为 0"
Assert-Contains "ui_load_sample3.log" "读取存档成功" "示例存档 3 读取成功"
Assert-Contains "ui_load_sample3.log" "已通关" "读档后关卡状态显示已通关"

Write-Host "`n== 结果 =="
if ($script:failures -eq 0) {
    Write-Host "ALL TESTS PASS" -ForegroundColor Green
    exit 0
}
Write-Host "$($script:failures) 项测试失败" -ForegroundColor Red
exit 1
