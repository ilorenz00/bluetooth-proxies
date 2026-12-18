"""Copy the Xiaomi S400 bindkey from tokens.json into secrets.yaml.

Matches the device by `s400_mac` from secrets.yaml, writes `s400_bindkey`
without printing it, then deletes tokens.json (it holds the keys of every
device in the Xiaomi account).

Usage: python set_s400_bindkey.py <tokens.json> <secrets.yaml>
"""
import json
import os
import re
import sys

tokens_path, secrets_path = sys.argv[1], sys.argv[2]


def norm(mac):
    return re.sub(r"[^0-9a-f]", "", (mac or "").lower())


try:
    with open(secrets_path, encoding="utf-8") as f:
        secrets = f.read()
    m = re.search(r'^s400_mac:\s*"?([0-9A-Fa-f:]{17})"?', secrets, re.M)
    if not m:
        sys.exit("s400_mac fehlt in secrets.yaml")
    want = norm(m.group(1))

    with open(tokens_path, encoding="utf-8") as f:
        data = json.load(f)

    found = None
    for server in data:
        for home in server.get("homes", []):
            for dev in home.get("devices", []):
                if norm(dev.get("mac")) == want:
                    key = (dev.get("BLE_DATA") or {}).get("beaconkey", "")
                    if re.fullmatch(r"[0-9a-fA-F]{32}", key):
                        found = (key.lower(), dev.get("name"), dev.get("model"), server.get("server"))
    if not found:
        sys.exit("Kein BLE-Schlüssel für die S400-MAC gefunden (Waage im Konto? Richtiger Server?)")

    key, name, model, srv = found
    line = f's400_bindkey: "{key}"'
    if re.search(r"^s400_bindkey:.*$", secrets, re.M):
        secrets = re.sub(r"^s400_bindkey:.*$", lambda _: line, secrets, flags=re.M)
    else:
        secrets = secrets.rstrip("\n") + "\n" + line + "\n"
    with open(secrets_path, "w", encoding="utf-8", newline="\n") as f:
        f.write(secrets)
    print(f"s400_bindkey eingetragen ({name}, {model}, Server {srv}).")
finally:
    if os.path.exists(tokens_path):
        os.remove(tokens_path)
        print("tokens.json gelöscht.")
