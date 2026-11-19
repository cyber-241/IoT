$ErrorActionPreference = "Stop"

$projectDir = Split-Path -Parent $MyInvocation.MyCommand.Path
$projectRootItem = Get-Item -LiteralPath $projectDir
$projectRealDir = if ($projectRootItem.LinkType -eq "Junction") {
    [System.IO.Path]::GetFullPath([string]$projectRootItem.Target)
} else {
    [System.IO.Path]::GetFullPath($projectDir)
}
$runtimeDir = Join-Path $projectDir ".node-red-runtime"
$nodeRed = Join-Path $runtimeDir "node_modules\.bin\node-red.cmd"
$mqttModule = Join-Path $runtimeDir "node_modules\mqtt\package.json"
$junctionPath = Join-Path $env:USERPROFILE "wokwi-nhom25"

Write-Host "Cau hinh do an Nhom 25..."

if (-not (Get-Command npm -ErrorAction SilentlyContinue)) {
    throw "Chua tim thay Node.js/npm. Hay cai Node.js LTS roi chay lai script."
}

if (-not (Test-Path -LiteralPath $nodeRed) -or -not (Test-Path -LiteralPath $mqttModule)) {
    Write-Host "Dang cai Node-RED 5.0.9 va MQTT.js vao .node-red-runtime..."
    npm install --prefix $runtimeDir node-red@5.0.9 mqtt@5.14.1
    if ($LASTEXITCODE -ne 0) {
        throw "Cai Node-RED/MQTT.js that bai."
    }
} else {
    Write-Host "Node-RED va MQTT.js da san sang."
}

if (Test-Path -LiteralPath $junctionPath) {
    $existing = Get-Item -LiteralPath $junctionPath
    if ($existing.LinkType -ne "Junction") {
        throw "Duong dan $junctionPath da ton tai nhung khong phai Junction. Hay doi ten/xoa thu muc do roi chay lai."
    }
    $junctionTarget = [System.IO.Path]::GetFullPath([string]$existing.Target)
    $expectedTarget = $projectRealDir
    if ($junctionTarget.TrimEnd('\') -ne $expectedTarget.TrimEnd('\')) {
        throw "Junction $junctionPath dang tro toi $junctionTarget, khong phai $expectedTarget. Hay doi ten/xoa junction cu roi chay lai."
    }
    Write-Host "Junction da ton tai: $junctionPath"
} else {
    New-Item -ItemType Junction -Path $junctionPath -Target $projectRealDir | Out-Null
    Write-Host "Da tao Junction: $junctionPath -> $projectRealDir"
}

Write-Host ""
Write-Host "Hoan tat. Trong VS Code, hay mo thu muc:"
Write-Host $junctionPath
Write-Host "Sau do Build PlatformIO va chay Wokwi: Start Simulator."
