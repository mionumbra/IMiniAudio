# IMiniAudio

Native miniaudio bindings for GameMaker, targeting Windows x64 and Android arm64.

[![Checks](https://github.com/mionumbra/IMiniAudio/actions/workflows/checks.yml/badge.svg)](https://github.com/mionumbra/IMiniAudio/actions/workflows/checks.yml)

English | [简体中文](README.zh-CN.md)

IMiniAudio exposes miniaudio **0.11.26** through `ima_*` functions, managed native handles, GameMaker buffers, and native providers for synchronous callbacks. The pinned upstream sources, including the matching Vorbis decoder, are included in this repository.

**Status:** all 931 public upstream functions have adapter entry points. This is an API inventory, not a claim that every function or platform path has been tested. Windows host tests and GameMaker VM/YYC smoke tests have passed; Android currently has native and Java compilation evidence only.

## Features

- Engine, sound, sound groups, streaming, fades, scheduling, and spatial audio.
- Device enumeration, playback/capture queues, and duplex audio.
- Data sources, VFS, resource management, and WAV/FLAC/MP3/Ogg Vorbis decoding.
- PCM and channel conversion, resampling, filters, waveforms, noise, and node graphs.
- Typed handles with generation checks, ownership tracking, borrowed views, and dependency validation.
- Android permission helpers and native lifecycle/focus handling; device behavior still needs validation.

## Start on Windows

The repository contains a GameMaker project and generated source. DLLs, shared libraries, and build caches are not committed, so build the extension before running the project.

The locally validated toolchain is Windows x64, Python 3.14, CMake 4.4, Visual Studio 2026 / MSVC 19.51, and GameMaker Runner 2026.0.0.23. The default native build and test scripts use Visual Studio 2026. extgen is needed when regenerating platform bindings; it is not needed to build the checked-in generated source.

```powershell
git clone https://github.com/mionumbra/IMiniAudio.git
cd IMiniAudio
python tools/verify.py --check-generated
python tools/build.py --target windows --config Release
python tools/sync_project.py --config Release --platform windows
```

Open [`project/project.yyp`](project/project.yyp) in GameMaker. The included sample object opens a file picker and plays the selected audio file on a loop. You can also compile through the CLI:

```powershell
python tools/gm.py compile project/project.yyp --target windows --runtime vm
```

All gm-cli commands, including the resource MCP, must go through `tools/gm.py`. It reads the current Windows system HTTP(S) proxy and fails if the proxy is unavailable. It never falls back to a direct connection or a hardcoded proxy port. The pinned dependency checks, Python tests, and adapter regeneration do not invoke gm-cli.

## Use in your own project

Bring these resources together, including each extension's files:

| Resource type | Names |
| --- | --- |
| Extensions | `IMiniAudio`, `ExtensionCore` |
| Scripts | `IMiniAudio_API`, `IMiniAudio_Internal`, `ExtensionCore_api`, `ExtensionCore_exports` |

**ExtensionCore is required.** The generated transport uses its buffers and value codecs. Copying only the IMiniAudio DLL or its two scripts is not sufficient.

Add [`examples/play_file.gml`](examples/play_file.gml) as a Script Asset for this small usage example.

Create event:

```gml
_imaPlayer = undefined;
_imaPlayer = (iminAudioExamplePlayFile("C:/Audio/music.ogg"));
ima_sound_set_volume((_imaPlayer.sound), 0.7);
```

Step event:

```gml
var _notifications = (ima_update());
```

Clean Up event:

```gml
if (!is_undefined(_imaPlayer)) {
	ima_sound_uninit(_imaPlayer.sound);
	ima_engine_uninit(_imaPlayer.engine);
	_imaPlayer = undefined;
};
```

Replace the example path with a file accessible to the native filesystem. A GameMaker Sound Asset ID is not a native file path. Release sounds before their engine; dependent resources keep their parents alive and prevent invalid destruction.

See the [API signatures](docs/generated/public-api.md), [interface contract](docs/api-contract.md), and [examples](examples/README.md) for other entry points. Some technical and handover documents are currently in Chinese.

## API conventions

- Upstream `ma_xxx` functions map to `ima_xxx`; for example, `ma_engine_init` becomes `ima_engine_init`.
- Initializers with output parameters return named fields, such as `{ result, engine }`. Check `result == IMA_SUCCESS` before using the handle. Status-only calls return the upstream result code; pure queries return their value directly.
- Configuration factories return mutable structs. Native objects use opaque managed handles, not raw pointers or GameMaker audio instance IDs.
- Use `ima_buffer(buffer, byteOffset)` for PCM and encoded-byte arguments. Frame counts, sample counts, and byte counts are distinct.
- Poll `ima_update()` on the GML thread for queued notifications. Audio callbacks run natively; synchronous custom callbacks require a compiled [native provider](docs/providers.md).
- The current GML facade uses a shared dynamic `__ima_call` transport and native name dispatch. It has marshaling and dispatch overhead; no per-function direct-binding performance claim is made.

## Build and validate

Build outputs are written below `.artifacts/bin/<platform>/<configuration>`. `sync_project.py` copies the built libraries and Android Java sources into the formal extension directory, verifies their hashes, and leaves `.yy/.yyp` metadata unchanged.

### Source checks and host tests

```powershell
python tools/verify.py --check-generated
python tools/test_native.py --config Debug
python tools/test_native.py --config Release
```

The GitHub Actions workflow runs dependency digest checks, the declaration inventory, Python tests, and generated-source stability on Windows. It does not run GameMaker, native audio tests, or Android device tests.

### Regenerate bindings

```powershell
python tools/generate_all.py --extgen D:/GM-ExtensionGenerator/extgen.exe
```

The validated generator is extgen `v1.d8c68bd`. Generated GML, C++, and platform glue must be regenerated from their source inputs. See [binding ownership](docs/handover/current/bindings.md) and [contributing](CONTRIBUTING.md).

### Android arm64

The validated native toolchain uses NDK r30-beta2 (`30.0.15729638-beta2`), API 26, and the static C++ runtime. SDK, NDK, Java, and Ninja paths can be supplied through the scripts' arguments. The Java contract check uses android-35 and real Runner interfaces, with Activity and transport stubs.

```powershell
python tools/build.py --target android --config Release
python tools/test_android_java.py
python tools/sync_project.py --config Release --platform android
```

The extension declares `RECORD_AUDIO`. Poll `ima_android_recording_permission()` and request permission with `ima_android_request_recording_permission()` before creating a capture device. APK installation, actual playback/capture, focus changes, and background/resume behavior still need device testing.

### GameMaker regression project

```powershell
python tools/stage.py --config Release --smoke
python tools/gm.py run .artifacts/runner-project/project.yyp --target windows --runtime vm
python tools/gm.py run .artifacts/runner-project/project.yyp --target windows --runtime native
```

Building the staged Windows/Android project requires the corresponding native libraries. YYC also requires the machine's `VsDevCmd.bat` through `gms2.windows.visualStudioSdk` in the staged `gm-options.json`, or a temporary toolchain option. A fresh staging copy includes the interactive sample, so it may also ask you to select an audio file. A successful smoke run requires `IMINIAUDIO_GML_RESULT checks=14 failures=0` and normal completion.

### File bundle

```powershell
python tools/package.py
```

This creates `.artifacts/dist/IMiniAudio-0.1.0.zip`, a resource file bundle with per-file SHA256 hashes and a sidecar archive checksum. It is not a `.yymps` package. **The current bundle does not include ExtensionCore**; supply that extension and its two scripts separately when moving to another project. The repository's GameMaker project includes those dependencies.

## Validation scope

| Target | Recorded evidence |
| --- | --- |
| Windows native Debug / Release | 5 suites and 19,360 checks per configuration; all passed |
| GameMaker Windows VM / YYC | 14 smoke checks each, using the Release DLL; normal exit |
| Formal GameMaker project | VM and YYC compilation; the interactive sample was also compiled with VM |
| Android arm64 | JNI build/link and Java contract compilation |
| Android APK / emulator / ARM device | Not yet validated |

The detailed [validation receipt](docs/handover/records/2026-11-26-validation.md) and [current status](docs/handover/current/status.md) record the dates, toolchains, limitations, and evidence. Hardware audio compatibility and pending resource-manager-job teardown stress are not covered by the table above.

## Project map

| Path | Purpose |
| --- | --- |
| `gml/`, `project/scripts/` | Handwritten facade helpers and generated GameMaker bindings |
| `native/src/iminiaudio/` | Managed runtime, providers, adapters, and lifecycle code |
| `bindings/` | Pinned public API/type inventory and adapter metadata |
| `tools/` | Generation, proxy, build, staging, sync, and verification scripts |
| `tests/`, `examples/` | Native/GML checks and usage examples |
| `third_party/` | Pinned upstream sources and licenses |

Start maintenance with [HANDOVER.md](HANDOVER.md), then [current status](docs/handover/current/status.md), the relevant topic, and its evidence records. For fixes and feature requests, use [GitHub Issues](https://github.com/mionumbra/IMiniAudio/issues).

## License

A project-wide license has not been selected yet. Vendored dependencies retain their upstream licenses; see [`third_party/miniaudio/LICENSE`](third_party/miniaudio/LICENSE) and the notices in the vendored sources.
