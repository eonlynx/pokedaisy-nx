# Work schedule

No dates: availability and hardware testing decide. The order matters: each
block assumes the previous one. Sizes: **S** (one session), **M** (2-4
sessions), **L** (1-2 weeks), **XL** (several weeks/external dependency).

This schedule follows the 100% audit in [`AUDIT_100.md`](AUDIT_100.md),
[`PARITY_GAPS.md`](PARITY_GAPS.md) and [`PORT_PLAN_100.md`](PORT_PLAN_100.md).
Current block: **Phase 6 Quick Menu/HUD landed** in
`dist/PokeDaisy-NX-android-classic-5.nro` (SHA-256
`B720A43ECE8BAE56F3BC4748C6196B7D6C07DC6F4619BEC22FA37B20A142DE4E`), 0
undefined symbols; hardware validation pending.

## Rules

- Android `app/` is the only truth; screenshots are diagnostics.
- UI first, backend second; missing engines show the Android blocked/notice
  state, never an omitted/cropped control.
- Nothing hand-drawn; generated assets or ported composables.
- One renderer, input/focus/touch, path/save and data model.
- HID touch on every Android-touch surface.
- At most one successful build per turn; zero when no C/C++ changed.
- Update `DONE.md`, `PENDING.md`, `HARDWARE_TEST.md` and the audit docs after
  every block.

## Order

| # | Block | Size | Depends on | Result |
|---|---|---|---|---|
| 0 | **100% audit** | M | - | Done: inventory, behaviour spec, gap matrix, plan, legacy ledger |
| 1 | **Renderer/asset foundation** | L | 0 | Phase 1 landed: RGBA tool atlas, panel cache, pre-rendered TOOLS cards; glyph atlas/dirty-rect telemetry open |
| 2 | **Classic GAMES parity** | L | 1 | Phase 2A+2B landed: classic frame + A/B/X/Y console adaptation, ADD header, 16-row menu, badges, touch/fling/long-press, one-screen media page. Screen-by-screen shadow audit open |
| 3 | **Launcher secondary UI + TOOLS + HELP** | L | 2 | Phase 3 launcher pieces landed: SORT BY, Search dialog/strip + live filter, offline DocsReader, Add menu, blocked notices. Full subdialogs/TOOLS backends open |
| 4 | **Full SETTINGS** | XL | 3 | Phase 4 landed: 28 screens, HOME search/tabs/footer, FOLDERS/BACKUPS/HIDDEN/COVER data, INFO/RENAME/COVER/RESTORE dialogs; remaining backends |
| 5 | **Companion shell + tabs** | XL | 1 | Phase 5 landed: Android 879x634/1317x950 shell, dynamic 10-tab bar + MORE + gear, 10 tabs through pd_ui/pd_snapshot, 15 settings pages; action bridge/popups open |
| 6 | **Quick Menu + HUD + touch** | XL | 5 | Phase 6 landed: native RING/GRID 15 actions + submenus, window-resolution HUD/status bar and D-pad/A/B pad; MOVE_ADVICE/editor open |
| 7 | **Cheats + save tools** | XL | 4,5 | `pk_cheats`, Gen 3 editor/trade, Pal Park/Transfer/Collection (PKSM-Core for 4/5) |
| 8 | **Link Play + achievements** | XL | 5 | `pk_link` 2-4 GBA, rcheevos UI/backend |
| 9 | **DS** | XL | 1,5 | melonDS/DSperate/BananaDS, DS wide/touch/battle |
| 10 | **Co-op transport** | XL | 5 | Native network/pairing/relay; C bridge already portable |
| 11 | **ROM patch/import, shaders/overlays, themes/fonts/language, setup, media/network** | XL | 4 | Remaining Android features |
| 12 | **Legacy removal** | M | 2-6 | Old `library.c` UI, old `main.c` pages, `companion_*`, `pause_ui`, core `quick_menu` drawing, 3DS drawing; keep backends |
| 13 | **Hardware performance/regression** | M | each milestone | 720p/1080p, handheld/tabletop/dock, 60fps, all inputs |

## Milestones

- **A — Reliable classic launcher:** 1-3. Exact visual/interaction parity, all
  menus/dialogs/TOOLS/HELP, blocked states, pre-rendered performance.
- **B — Full Android Companion:** 5-6. Every tab, Quick Menu, HUD, touch.
- **C — Tools and saves:** 7. Cheats, editor/trade/Pal Park/Transfer/Collection.
- **D — Multiplayer/DS:** 8-10. Link Play, achievements, DS, co-op.
- **E — Remaining features and cleanup:** 11-12.
- **F — Hardware sign-off:** 13.

## Parallel work

- Documentation and hardware tests do not block code.
- Phase 7 save tools can parallel Phase 6 HUD if files are disjoint.
- Phase 11 features can parallel Phase 9 DS only when they do not touch the
  same renderer/input state.
- Legacy deletion starts only after the replacement is code-complete.

## What not to start yet

- Codex UI work before Phase 1 textures/9-slice: it would be redone.
- Backend work before the Android UI/blocked state exists.
- Co-op network/DS before the single-screen UI and renderer foundation.
- Any screenshot-derived design or hand-drawn asset.

## Definition of done

1. Builds with no undefined symbols.
2. GB/GBC/GBA still work; saves/states/FF/rewind intact.
3. Every phase item is present per `PARITY_GAPS.md`, not a subset.
4. Touch and controller work; no invisible cursor or dead control.
5. Visual/perf target met (60fps; no per-frame procedural assets).
6. Legacy gate passed; no second renderer/UI stack.
7. Hardware tested or explicitly marked pending.
8. NRO hash/size and commits recorded; protected NROs untouched.
