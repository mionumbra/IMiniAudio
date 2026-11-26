"""Small stdio MCP client. Resource edits must use tools exposed by gm-cli's MCP server."""
from __future__ import annotations
import argparse
import json
from pathlib import Path
import queue
import subprocess
import sys
import threading

ROOT = Path(__file__).resolve().parents[1]
class ResourceClient:
    def __init__(self, project=None):
        out = ROOT / ".artifacts/mcp"
        out.mkdir(parents=True, exist_ok=True)
        self.log = (out / "server.log").open("a", encoding="utf-8")
        command=[sys.executable, str(ROOT / "tools/gm.py"), "resourcetool", "mcp"]
        if project: command.append(str(Path(project).resolve()))
        self.proc = subprocess.Popen(command, stdin=subprocess.PIPE, stdout=subprocess.PIPE, stderr=self.log, text=True, encoding="utf-8", bufsize=1)
        self.messages = queue.Queue()
        def reader():
            for line in self.proc.stdout:
                try:
                    self.messages.put(json.loads(line))
                except ValueError:
                    self.log.write(line)
                    self.log.flush()
            self.messages.put({"error": "MCP process exited", "id": -1})
        threading.Thread(target=reader, daemon=True).start()
        self.counter = 0
        self.request("initialize", {"protocolVersion": "2024-11-05", "capabilities": {}, "clientInfo": {"name": "IMiniAudio-resource-client", "version": "0.1.0"}}, timeout=180)
        self.send({"jsonrpc": "2.0", "method": "notifications/initialized"})
    def send(self, packet):
        self.proc.stdin.write(json.dumps(packet, ensure_ascii=False) + "\n")
        self.proc.stdin.flush()
    def request(self, method, params, timeout=60):
        self.counter += 1
        call_id = self.counter
        self.send({"jsonrpc": "2.0", "id": call_id, "method": method, "params": params})
        while True:
            message = self.messages.get(timeout=timeout)
            if message.get("id") == -1:
                raise RuntimeError(message["error"])
            if message.get("id") != call_id:
                continue
            if "error" in message:
                raise RuntimeError(json.dumps(message["error"]))
            return message["result"]
    def call(self, name, arguments):
        result = self.request("tools/call", {"name": name, "arguments": arguments})
        if result.get("isError"):
            raise RuntimeError(json.dumps(result, ensure_ascii=False))
        return result
    def close(self):
        self.proc.stdin.close()
        try:
            self.proc.wait(timeout=5)
        except subprocess.TimeoutExpired:
            self.proc.terminate()
            self.proc.wait(timeout=5)
        self.log.close()

def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("action", choices=["list", "call"])
    parser.add_argument("name", nargs="?")
    parser.add_argument("arguments", nargs="?", default="{}")
    args = parser.parse_args()
    client = ResourceClient()
    try:
        if args.action == "list":
            result = client.request("tools/list", {})
            destination = ROOT / ".artifacts/mcp/tools.json"
            destination.write_text(json.dumps(result, ensure_ascii=False, indent=2), encoding="utf-8")
            for tool in result.get("tools", []):
                print(tool["name"], tool.get("description", "")[:140])
        else:
            print(json.dumps(client.call(args.name, json.loads(args.arguments)), ensure_ascii=False, indent=2))
    finally:
        client.close()
if __name__ == "__main__":
    main()
