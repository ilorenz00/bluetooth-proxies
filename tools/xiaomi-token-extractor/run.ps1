# Fetch the Xiaomi S400 bindkey and write it into ../../secrets.yaml.
# Run from PowerShell:  powershell -ExecutionPolicy Bypass -File tools\xiaomi-token-extractor\run.ps1
$ErrorActionPreference = 'Stop'
$here = $PSScriptRoot
$repo = Resolve-Path (Join-Path $here '..\..')
$py = Join-Path $here 'venv\Scripts\python.exe'
$tokens = Join-Path $here 'tokens.json'

if (-not (Test-Path $py)) {
    $uv = (Get-Command uv -ErrorAction SilentlyContinue).Source
    if (-not $uv) {
        $uv = Get-ChildItem "$env:LOCALAPPDATA\Microsoft\WinGet\Packages" -Recurse -Filter uv.exe -ErrorAction SilentlyContinue |
            Select-Object -First 1 -ExpandProperty FullName
    }
    if ($uv) {
        & $uv venv -q (Join-Path $here 'venv')
        & $uv pip install -q --python $py -r (Join-Path $here 'requirements.txt')
    } else {
        python -m venv (Join-Path $here 'venv')
        & $py -m pip install -q -r (Join-Path $here 'requirements.txt')
    }
}

& $py -I (Join-Path $here 'token_extractor.py') -o $tokens
if (Test-Path $tokens) {
    & $py -I (Join-Path $here 'set_s400_bindkey.py') $tokens (Join-Path $repo 'secrets.yaml')
} else {
    Write-Host 'Keine tokens.json erzeugt (Login fehlgeschlagen?).'
}
