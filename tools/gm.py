"""Run every GameMaker CLI command through the current Windows system proxy."""
from __future__ import annotations
import json
import os
from pathlib import Path
import shutil
import subprocess
import sys
from urllib.parse import urlsplit

ROOT = Path(__file__).resolve().parents[1]

class ProxyError(RuntimeError):
    pass

def _proxy_url(value: str) -> str:
    value = value.strip()
    if "://" not in value:
        value = "http://" + value
    parsed = urlsplit(value)
    try:
        port = parsed.port
    except ValueError as exc:
        raise ProxyError("Invalid system proxy port") from exc
    if parsed.scheme not in ("http", "https") or not parsed.hostname or not port or parsed.path not in ("", "/") or parsed.query or parsed.fragment:
        raise ProxyError("System proxy must be an HTTP(S) proxy with a host and port")
    return value.rstrip("/")

def proxy_environment(base: dict[str, str], enabled: bool, server: str) -> dict[str, str]:
    if not enabled or not server.strip():
        raise ProxyError("Windows system proxy is disabled or empty; gm-cli cannot run directly")
    entries: dict[str, str] = {}
    for entry in server.split(";"):
        if "=" in entry:
            protocol, value = entry.split("=", 1)
            entries[protocol.strip().lower()] = value.strip()
        elif entry.strip():
            entries["all"] = entry.strip()
    http = entries.get("http", entries.get("all", entries.get("https", "")))
    https = entries.get("https", entries.get("all", entries.get("http", "")))
    if not http or not https:
        raise ProxyError("Windows system proxy has no HTTP(S) endpoint")
    http, https = _proxy_url(http), _proxy_url(https)
    env = dict(base)
    for key, value in {
        "HTTP_PROXY": http, "http_proxy": http,
        "HTTPS_PROXY": https, "https_proxy": https,
        "ALL_PROXY": https, "all_proxy": https,
        "NO_PROXY": "localhost,127.0.0.1,::1", "no_proxy": "localhost,127.0.0.1,::1",
        "npm_config_proxy": http, "npm_config_https_proxy": https,
        "NODE_USE_ENV_PROXY": "1", "NODE_USE_SYSTEM_CA": "1",
    }.items():
        env[key] = value
    return env

def system_proxy_environment() -> dict[str, str]:
    if sys.platform != "win32":
        raise ProxyError("This tool requires the current Windows system proxy")
    import winreg
    with winreg.OpenKey(winreg.HKEY_CURRENT_USER, r"Software\Microsoft\Windows\CurrentVersion\Internet Settings") as key:
        try:
            enabled = bool(winreg.QueryValueEx(key, "ProxyEnable")[0])
            server = str(winreg.QueryValueEx(key, "ProxyServer")[0])
        except FileNotFoundError as exc:
            raise ProxyError("Windows system proxy is not configured") from exc
    return proxy_environment(dict(os.environ), enabled, server)

def cli_command() -> list[str]:
    node = shutil.which("node")
    command = shutil.which("gm-cli")
    if not node or not command:
        raise RuntimeError("Install Node.js 24+ and @gamemaker/gm-cli before running this tool")
    version = subprocess.check_output([node, "-p", "process.versions.node"], text=True).strip()
    if int(version.split(".")[0]) < 24:
        raise RuntimeError("Node.js 24+ is required so NODE_USE_ENV_PROXY is enforced")
    cli = Path(command).parent / "node_modules/@gamemaker/gm-cli/dist/cli.js"
    if not cli.is_file():
        raise RuntimeError("Cannot locate installed gm-cli JavaScript entry point")
    return [node, str(cli)]

def main() -> int:
    try:
        env = system_proxy_environment()
        command = cli_command()
        proxy = urlsplit(env["HTTPS_PROXY"])
        print(f"IMiniAudio: gm-cli via Windows system proxy {proxy.hostname}:{proxy.port}", file=sys.stderr, flush=True)
        args=[str(Path(x).resolve()) if x.lower().endswith(".yyp") and Path(x).is_file() else x for x in sys.argv[1:]]
        return subprocess.call(command + args, cwd=ROOT / "project", env=env)
    except (OSError, RuntimeError) as exc:
        print(f"IMiniAudio gm-cli: {exc}", file=sys.stderr)
        return 1

if __name__ == "__main__":
    raise SystemExit(main())
