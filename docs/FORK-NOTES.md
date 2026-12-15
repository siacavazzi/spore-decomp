# Fork notes: survey of upstream forks and pull requests (2026-12-15)

Surveyed at upstream `414215d`: 14 public forks and 1,395 pull requests on NoahBPeterson/spore-decomp. Each fork's
branches were compared with upstream `main`; open and closed-unmerged PRs were test-merged against `main`.

## Finding

The project is very active and merges contributor PRs within about a day, so nearly all fork work is already
upstream. No fork or PR does macOS, Metal, SDL, 64-bit or other platform work. Upstream itself already supports macOS
for its tooling (Wine + msitools) and documents running a rebuilt exe under CrossOver (`docs/hybrid.md`).

## Merged into this fork

| Source | What | Why |
| --- | --- | --- |
| PR #1425 (sute-tamas) | 4 byte-exact functions | New matches, clean merge |
| PR #1418 (davurphy) | 21 byte-exact functions in SPEditors and SPBake | New matches, clean merge |
| PR #1399 (Skyro468) | 28 global dynamic initializers | New matches, clean merge |
| PR #1304 (mauselol) | `SLnext` | New match, clean merge |
| MetaSerpent fork, `codex/retail-properties-2026-11-12` | `src/resource/` package overlay stack, `.prop` PropertyList reader, inheritance resolver, PropertyDatabase, fuzz tests, `prop_audit` | Portable C++17 that builds natively on macOS; the data layer a native port needs. 6 tests pass. |

The four PRs were open upstream and unmerged at survey time; their byte-match CI was not re-run here. If upstream
merges them later, syncing will merge cleanly (same file contents).

## Left out, and why

- **MetaSerpent's `src/runtime/`** (terrain, creature physics, navigation, software renderer, Win32/X11 window): new
  code written by an AI agent, not recovered from Spore, and no macOS window back end. Not a basis for a faithful
  port. Its README change also conflicts with upstream.
- **WIP, claim and notes-only PRs** (#1410, #1409, #1408, #1406, #1401, #1400, #1394, #1373, #1305, #1233, #1223,
  #1208, #1203, #1201, #1187, #1136): no new matches.
- **Reservation PRs** (#1422, #1059, #924 to #927, #771 to #782 and similar): bookkeeping for upstream's claim system.
- **Link PRs #1253, #1256, #1257, #1267**: closed unmerged; their content is already in `main` or was superseded by
  later link PRs (#1259, #1264).
- **Older conflicting PRs** (#280 to #283, #303, #304, MugenMan #831, #832): stale against current `main`; the
  functions were matched by other PRs or the tooling changed since.
- **davurphy #1096** (orchestration docs and tools): process tooling for running AI agents, not needed for the port.
- **Forks with no extra work**: Spider-Maiden, UncleAcid1. Other fork branches (turtnip, supercid87, MugenMan,
  davurphy, dye-cassette, ThijnBr, audrey-grayson, skrblk) are PR branches already merged or listed above.

## Keeping in sync

    git remote add upstream https://github.com/NoahBPeterson/spore-decomp
    git fetch upstream && git merge upstream/main
