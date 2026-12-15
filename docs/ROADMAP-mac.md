# Fork roadmap: from the decomp to a native Apple Silicon Spore

This fork (`siacavazzi/spore-decomp`) tracks [NoahBPeterson/spore-decomp](https://github.com/NoahBPeterson/spore-decomp)
and adds work aimed at one long-term goal: a native arm64 macOS build of Spore, developed on a Mac with no Windows
machine. Upstream's goal is different (a byte-exact rebuild of the 32-bit Windows `SporeApp.exe`), but it is the
foundation: nothing below is possible until the rebuilt exe runs.

Written 2026-12-15, at upstream `414215d`. Estimates assume one part-time developer and that upstream keeps its current
pace; they are guesses, not commitments.

## Where things stand (2026-12-15)

- Matching: about 79% of functions byte-exact by count, about 34% by code size; about 97% have compilable source.
- Linking: `tools/link/` links a whole `SporeApp.exe` from source, but anything not ours yet is a stub that exits.
  The daily link report (`link-report` branch) for 2026-12-15 shows **8,127 missing functions** and
  **about 64,000 unresolved calls**, down from 18,267 missing on 2026-12-10.
- Running: the shelved "hybrid" exe (retail code with ours spliced in) booted to the galaxy menu on an M1 Pro under
  CrossOver 26.3 (`docs/hybrid.md`).
- Portable code today: only `src/resource/` (DBPF, RefPack, hashes, and in this fork the `.prop` property layer) is
  plain C++17 that builds natively on macOS.
- The game code is Ghidra-style 32-bit C++: integers used as pointers, hard-coded field offsets, thiscall/stdcall,
  SSE intrinsics, x87 precision modes, D3D9 through RenderWare, and statically linked Havok 3.1.

## What this fork adds over upstream

See `docs/FORK-NOTES.md` for the survey of every fork and pull request. In short: four open upstream PRs with new
byte-exact matches, and MetaSerpent's portable `.prop` / package-stack layer with its tests.

## Phase 0: Mac-only development setup (about 1 week)

Goal: run upstream's whole workflow on the Mac, natively where possible and under Wine where it must be.

1. Tools: `brew install python@3.12 cmake ninja msitools coreutils git-lfs` (coreutils supplies the `timeout` the
   setup scripts call). A Wine build that runs 32-bit Windows programs on Apple Silicon: CrossOver (what the
   maintainer uses) or a free macOS Wine build; it runs under Rosetta 2 (`softwareupdate --install-rosetta`).
2. Game: Spore from Steam or GOG, installed in a CrossOver bottle (see `docs/hybrid.md` for the Steam bottle layout).
3. Toolchain and analysis image, following the README:
   `setup_toolchain.sh`, `setup_oss.sh`, then `tools/contrib/make_image.py` on your `SporeApp.exe` (must print IMAGE OK).
4. Smoke tests: `task.py --list` and `check.py` on one function; build `src/resource` natively with CMake and run
   `ctest` (with `SPORE_DATA` pointing at the game's `Data/` for the corpus tests).
5. Fork hygiene: `git remote add upstream https://github.com/NoahBPeterson/spore-decomp`, then merge `upstream/main`
   into `main` weekly. Matching changes go upstream as PRs; Mac-port work stays here until it is useful upstream.

Done when: `check.py` reports MATCH for a known-matched function on the Mac, and the resource tests pass on arm64.

## Phase 1: a rebuilt 32-bit exe that runs under Wine (about 3 to 9 months, tied to upstream)

Goal: `tools/link/link.py` produces a `SporeApp.exe` with no stubs on the paths the game uses, and it reaches the
galaxy menu, then a creature game, under CrossOver.

- Run `tools/link/` locally and follow `SporeApp.trap.txt` / crash reports to find which missing functions the game
  actually hits first. Fixing those (source for missing functions, wrong calling conventions, unresolved names) helps
  upstream directly, so send it there.
- Track the burndown in the link report: missing functions and unresolved calls toward zero on the boot path.
- Revive `tools/hybrid/` as a debugging aid when a fully linked exe crashes: splice the suspect functions into retail.

Done when: the linked exe plays a few minutes of each stage under Wine without hitting a stub.

## Phase 2: a platform seam, still 32-bit Windows (about 2 to 4 months)

Goal: every OS call goes through one small layer we own, so later phases swap the layer instead of touching game code.

- Inventory Win32 imports (window, messages, input, timers, files, threads, registry, `MessageBoxA`, Steam API) from
  the link map, and route them through `src/platform/` with a Win32 implementation first.
- Add an SDL3 implementation of the same layer (window, input, timers, audio device) and switch to it in the Windows
  build; it should still run under Wine.
- Replace the Steam checks (`SteamAPI_Init`, `BIsSubscribedApp`) with a stub, for a build that runs from your own
  copy of the data.

Done when: the Windows build runs with SDL3 handling the window and input.

## Phase 3: graphics off Direct3D 9 (about 3 to 6 months)

Goal: RenderWare's D3D9 back end draws through something that exists on macOS.

- Short path while still under Wine: D3D9 → DXVK → MoltenVK → Metal, to measure and to find rendering bugs early.
- Native path: put a D3D9-shaped interface in front of the renderer and implement it on Metal (directly, or via a
  portable layer such as bgfx or a D3D9-on-Vulkan implementation plus MoltenVK). The fixed-function and shader-model
  2/3 shaders Spore ships need translating to Metal Shading Language.
- Audio and video playback follow the same pattern if they are not already covered by Phase 2.

Done when: the game renders the same frames through the new back end as through D3D9, on Windows or under Wine.

## Phase 4: portable C++ and 64-bit (about 6 to 12+ months, the bulk of the work)

Goal: the game compiles with Clang for a non-Windows target.

- Compile the game with Clang targeting 32-bit first (clang-cl, then i386 Linux or i386 macOS-style flags) to separate
  "MSVC-only C++" problems from "32-bit assumptions" problems.
- Then 64-bit: replace integers used as pointers, hard-coded member offsets and `sizeof` assumptions with real types
  (upstream's Phase 2 readability work, `docs/phase2.md`, is exactly this and is worth contributing to); remove
  calling-convention annotations; replace x87 precision-mode dependencies and check float results against retail.
- Havok 3.1: it is statically linked, so its functions are in the decomp; they need the same 64-bit cleanup, or the
  physics need replacing with a modern engine behind a small interface.
- Serialized data (saves, `.prop`, packages) must keep 32-bit layouts on disk: read them through `src/resource/`
  style parsers, not by casting memory.

Done when: an x86-64 build (Linux or macOS under Rosetta) runs the game.

## Phase 5: native arm64 macOS (about 1 to 3 months)

- Build for arm64 with Clang, fix SSE intrinsics (sse2neon or plain C++), check float determinism.
- App bundle, data-path selection, code signing and notarization.

Done when: `Spore.app` runs natively on Apple Silicon with your own game data.

## Rough timeline

| Phase | What | Estimate |
| --- | --- | --- |
| 0 | Mac-only dev setup | 1 week |
| 1 | Rebuilt 32-bit exe runs under Wine | 3 to 9 months (depends on upstream) |
| 2 | Platform seam + SDL3 | 2 to 4 months |
| 3 | Graphics off D3D9 | 3 to 6 months |
| 4 | Portable C++ and 64-bit | 6 to 12+ months |
| 5 | Native arm64 macOS | 1 to 3 months |

Phases 2 and 3 can overlap Phase 1 once the linked exe boots. End to end this is a multi-year project; playing Spore
on a Mac today is best done with the retail game under CrossOver or another Wine build.
