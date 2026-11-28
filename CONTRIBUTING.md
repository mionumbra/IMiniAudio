# Contributing to IMiniAudio

Start with [README.md](README.md) for setup and [HANDOVER.md](HANDOVER.md) for the current implementation and evidence. Please open an issue for a bug or a proposed change; include a small reproducible case when possible.

## Before changing code

- Read `docs/handover/current/status.md` and the topic you are changing. Check statements against source and recorded tests.
- Keep the miniaudio version and source hashes pinned. API inventory counts describe adapter coverage, not individual runtime validation.
- Do not edit generated files directly. Change the handwritten implementation, metadata, or generator, then regenerate the affected outputs.
- Update `architecture.md` before changing ownership, threading, or return shapes. Record platform-specific evidence separately.

## Local checks

```powershell
python tools/verify.py --check-generated
git diff --check
```

The source checks use the committed metadata and do not require extgen, GameMaker, a native compiler, or a system proxy. For native changes, also run the relevant host suites with `python tools/test_native.py --config Debug` and `--config Release` using the documented Windows toolchain.

Use `python tools/gm.py` for every gm-cli command and the resource MCP. The launcher requires the current Windows system HTTP(S) proxy. Do not commit machine-specific SDK paths, proxy endpoints, credentials, build output, or caches.

## Resources and generated files

Formal GameMaker `.yy/.yyp` edits use the configured GameMaker resource MCP. extgen emits extension declarations into a staging directory; the earlier single-file metadata import was explicitly authorized and is not a general exception. See [binding ownership](docs/handover/current/bindings.md).

Handwritten GML follows the conventions in [AGENTS.md](AGENTS.md): TAB indentation, `_`-prefixed parameters/locals, existing public API names, and terminated control blocks. Preserve native resource ownership and cleanup order.

## Pull requests

Explain the concrete problem, resulting behavior, and validation you ran. Separate Windows host, VM, YYC, Android compilation, emulator, and ARM device evidence. If a check needs a compiler, GameMaker installation, audio hardware, or device you did not use, state that limit rather than marking it passed.

Update the related current topic and add a handover record when a change affects an interface, ownership, platform behavior, or build/release workflow. Keep unrelated changes out of the patch.
