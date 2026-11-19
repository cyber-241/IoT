$ErrorActionPreference = "Stop"

$projectDir = Split-Path -Parent $MyInvocation.MyCommand.Path
$runtimeDir = Join-Path $projectDir ".node-red-runtime"
$userDir = Join-Path $projectDir ".node-red-data"
$flowFile = Join-Path $projectDir "nodered_flow.json"
$nodeRed = Join-Path $runtimeDir "node_modules\.bin\node-red.cmd"

if (-not (Test-Path -LiteralPath $nodeRed)) {
    Write-Host "Chua co Node-RED. Dang chay SETUP_PROJECT.ps1..."
    & (Join-Path $projectDir "SETUP_PROJECT.ps1")
    if (-not (Test-Path -LiteralPath $nodeRed)) {
        throw "Khong the cai Node-RED. Hay kiem tra Node.js/npm va ket noi Internet."
    }
}

if (-not (Test-Path -LiteralPath $flowFile)) {
    throw "Khong tim thay nodered_flow.json trong thu muc do an."
}

New-Item -ItemType Directory -Path $userDir -Force | Out-Null

Write-Host "Node-RED cua Nhom 25 dang khoi dong..."
Write-Host "Mo trinh duyet tai: http://127.0.0.1:1880"
Write-Host "Nhan Ctrl+C de dung Node-RED."

& $nodeRed --userDir $userDir --title "Nhom 25 - De tai 52" $flowFile
