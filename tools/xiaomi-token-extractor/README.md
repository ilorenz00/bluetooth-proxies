# Xiaomi cloud tokens extractor

`token_extractor.py`, `requirements.txt` and `LICENSE` are an unmodified copy of
[PiotrMachowski/Xiaomi-cloud-tokens-extractor](https://github.com/PiotrMachowski/Xiaomi-cloud-tokens-extractor)
v1.5.1 (MIT License).

It logs in to the Xiaomi cloud (QR code or password) and lists the devices of
the account with their keys. The S400 scale needs its "BLE KEY" as
`s400_bindkey` for `devices/xiaomi-s400.yaml`.

```powershell
powershell -ExecutionPolicy Bypass -File tools\xiaomi-token-extractor\run.ps1
```

`run.ps1` creates a local venv, runs the extractor, then `set_s400_bindkey.py`
writes the key of the device matching `s400_mac` into `secrets.yaml` without
printing it and deletes `tokens.json`. Choose `q` to log in with the QR code
from the Xiaomi Home app. The extractor briefly serves the QR code or captcha
image on port 31415.
