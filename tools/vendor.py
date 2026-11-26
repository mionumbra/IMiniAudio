"""Fetch the pinned upstream sources through the current Windows system proxy."""
from __future__ import annotations
import hashlib
import json
from pathlib import Path
import urllib.request
from gm import system_proxy_environment

ROOT = Path(__file__).resolve().parents[1]
VERSION = "0.11.26"
EXPECTED_HEADER = "6b376c7fbb1352ba1e0e432ab66069b335ea9405e45cb6c30b97ef0f3c9c3e0e"

def main():
    env = system_proxy_environment()
    opener = urllib.request.build_opener(urllib.request.ProxyHandler({"http": env["HTTP_PROXY"], "https": env["HTTPS_PROXY"]}))
    def fetch(url):
        print("Fetching", url, flush=True)
        with opener.open(urllib.request.Request(url, headers={"User-Agent": "IMiniAudio"}), timeout=45) as response:
            return response.read()
    base = f"https://raw.githubusercontent.com/mackron/miniaudio/{VERSION}/"
    tree = json.loads(fetch(f"https://api.github.com/repos/mackron/miniaudio/git/trees/{VERSION}?recursive=1"))
    vorbis = [item["path"] for item in tree["tree"] if item["path"].endswith("stb_vorbis.c")]
    if len(vorbis) != 1:
        raise RuntimeError(f"Expected one pinned Vorbis source, found {vorbis}")
    sources = [("miniaudio.h", "third_party/miniaudio/miniaudio.h"), ("LICENSE", "third_party/miniaudio/LICENSE"), (vorbis[0], "third_party/stb_vorbis/stb_vorbis.c")]
    lock = {"miniaudioVersion": VERSION, "sources": []}
    for remote, local in sources:
        data = fetch(base + remote)
        digest = hashlib.sha256(data).hexdigest()
        if remote == "miniaudio.h" and digest != EXPECTED_HEADER:
            raise RuntimeError("Pinned miniaudio header digest mismatch")
        path = ROOT / local
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_bytes(data)
        lock["sources"].append({"path": local, "url": base + remote, "sha256": digest})
    (ROOT / "third_party/lock.json").write_text(json.dumps(lock, indent=2) + "\n", encoding="utf-8",newline='\n')
    print("Pinned sources fetched and checksummed", flush=True)
if __name__ == "__main__":
    main()
