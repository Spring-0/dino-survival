param(
    [string]$Project = "C:\Users\sprin\Desktop\Workspace\arkscale-wt-phase0\ArkscaleGame\ArkscaleGame.uproject",
    [string]$Target = "ArkscaleGameEditor",
    [string]$Platform = "Win64",
    [string]$Config = "Development",
    [int]$StallSeconds = 180,
    [switch]$LaunchEditor,
    [string]$LedgerPath = ""
)

$ErrorActionPreference = "Stop"
$env:FASTBUILD_EXECUTABLE_PATH = "D:\Tools\fastbuild\bin\FBuild.exe"
$env:FASTBUILD_BROKERAGE_PATH = "D:\Tools\fastbuild\brokerage"
$BuildBat = "C:\Program Files\Epic Games\UE_5.8\Engine\Build\BatchFiles\Build.bat"
$UbtLog = Join-Path $env:LOCALAPPDATA "UnrealBuildTool\Log.txt"
$Editor = "C:\Program Files\Epic Games\UE_5.8\Engine\Binaries\Win64\UnrealEditor.exe"

function Write-Ledger([string]$Action, [string]$Summary, [string]$Outcome) {
    if (-not $LedgerPath) { return }
    $entry = @{ timestamp = (Get-Date).ToUniversalTime().ToString("yyyy-MM-ddTHH:mm:ssZ"); tool = "uebuild.ps1"; action = $Action; summary = $Summary; outcome = $Outcome } | ConvertTo-Json -Compress
    Add-Content -Path $LedgerPath -Value $entry -Encoding utf8
}

function Invoke-Build([int]$Attempt) {
    $ubtLogStamp = (Get-Item $UbtLog -ErrorAction SilentlyContinue).LastWriteTime
    $proc = Start-Process -FilePath "cmd.exe" -ArgumentList "/c `"`"$BuildBat`" $Target $Platform $Config -project=`"$Project`"`"" -PassThru -NoNewWindow -RedirectStandardOutput "$env:TEMP\uebuild_out.txt" -RedirectStandardError "$env:TEMP\uebuild_err.txt"
    $deadline = (Get-Date).AddSeconds($StallSeconds)
    while (-not $proc.HasExited) {
        Start-Sleep -Seconds 10
        $log = Get-Item $UbtLog -ErrorAction SilentlyContinue
        if ($log -and $log.LastWriteTime -gt $ubtLogStamp) {
            $tail = (Get-Content $UbtLog -Tail 6 -ErrorAction SilentlyContinue) -join " "
            if ($tail -match "Total time in FASTBuild executor|FBuild: OK|Result: Succeeded|Result: Failed") {
                if ((Get-Date) -gt $deadline) {
                    Write-Host "[uebuild] UBT finished executor work but process alive past $StallSeconds s (attempt $Attempt). Killing our tree and retrying once."
                    Write-Ledger "watchdog_kill" "UBT log shows completion ($($tail.Substring(0, [Math]::Min(120, $tail.Length)))) but process did not exit; killed own tree, attempt $Attempt" "retried"
                    Stop-Process -Id $proc.Id -Force -ErrorAction SilentlyContinue
                    Get-Process -Name dotnet -ErrorAction SilentlyContinue | Where-Object { $_.Parent.Id -eq $proc.Id -or ($_.StartTime -gt $proc.StartTime -and $_.StartTime -lt $proc.ExitTime) } | Stop-Process -Force -ErrorAction SilentlyContinue
                    Start-Sleep -Seconds 3
                    return -1
                }
                $deadline = (Get-Date).AddSeconds(60)
            }
            if ($tail -match "Result: Failed|BUILD FAILED") { break }
        }
    }
    if ($proc.HasExited) { return $proc.ExitCode }
    return -2
}

if ($LaunchEditor) {
    Write-Host "[uebuild] launching editor (MCP port 8000, zen-free DDC)"
    Start-Process -FilePath $Editor -ArgumentList "`"$Project`" -ModelContextProtocolStartServer -ModelContextProtocolPort=8000 -DDC=InstalledNoZenLocalFallback -nosplash"
    Write-Ledger "editor_launch" "Editor launched with MCP port 8000 and InstalledNoZenLocalFallback DDC" "done"
    exit 0
}

$mutex = New-Object System.Threading.Mutex($false, "Global\ArkscaleUEBuild")
if (-not $mutex.WaitOne(600000)) { Write-Host "[uebuild] timed out waiting for the machine-wide build lock"; exit 3 }
try {
    Write-Host "[uebuild] queue acquired; building $Target $Platform $Config"
    $code = Invoke-Build 1
    if ($code -eq -1) {
        Write-Host "[uebuild] retrying once after stall"
        $code = Invoke-Build 2
    }
    $out = Get-Content "$env:TEMP\uebuild_out.txt" -Tail 8 -ErrorAction SilentlyContinue
    Write-Host ($out -join "`n")
    if ($code -eq 0 -or $null -eq $code) { Write-Ledger "build" "$Target $Platform $Config exit 0" "pass"; Write-Host "[uebuild] SUCCESS"; exit 0 }
    Write-Ledger "build" "$Target $Platform $Config exit $code" "fail"
    Write-Host "[uebuild] FAILED exit $code"; exit 1
}
finally { $mutex.ReleaseMutex(); $mutex.Dispose() }
