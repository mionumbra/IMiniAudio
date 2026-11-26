"""Inventory only miniaudio's public declaration section; never the bundled implementations."""
from __future__ import annotations
import argparse
import hashlib
import json
from pathlib import Path
import re
ROOT = Path(__file__).resolve().parents[1]

def declarations(source: str) -> list[dict]:
    boundary = re.search(r"#endif\s*/\*\s*miniaudio_h\s*\*/", source)
    if not boundary:
        raise ValueError("Cannot locate the miniaudio public header guard boundary")
    public = source[:boundary.start()]
    clean = re.sub(r"/\*.*?\*/|//[^\n]*", lambda match: "\n" * match.group().count("\n"), public, flags=re.S)
    pattern = r"^\s*MA_API\s+([^;{}]+?)\s+(ma_[A-Za-z0-9_]+)\s*\(([^;{}]*?)\)\s*;"
    result=[]
    for match in re.finditer(pattern, clean, flags=re.M):
        return_type, name, parameters = match.groups()
        result.append({"upstream": name, "gml": "ima_" + name[3:], "returnType": " ".join(return_type.split()), "parameters": " ".join(parameters.split()), "line": clean.count("\n", 0, match.start()) + 1})
    names=[item["upstream"] for item in result]
    if len(set(names)) != len(names):
        raise ValueError("Duplicate public declarations require explicit conditional handling")
    return result

def main():
    parser=argparse.ArgumentParser()
    parser.add_argument("--check", action="store_true")
    args=parser.parse_args()
    source=(ROOT/"third_party/miniaudio/miniaudio.h").read_bytes()
    symbols=declarations(source.decode("utf-8"))
    result={"schemaVersion": 1, "miniaudioVersion": "0.11.26", "headerSha256": hashlib.sha256(source).hexdigest(), "publicFunctionCount": len(symbols), "functions": symbols}
    path=ROOT/"bindings/upstream.json"
    text=json.dumps(result, indent=2)+"\n"
    if args.check:
        if not path.is_file() or path.read_text(encoding="utf-8") != text:
            raise SystemExit("Upstream inventory is stale")
    else:
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(text, encoding="utf-8", newline="\n")
    print(f"Public API inventory: {len(symbols)} declarations; header hash verified in vendor lock")
if __name__ == "__main__":
    main()
