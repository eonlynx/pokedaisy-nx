# Research: done and still open

> The 100% source audit is in [`AUDIT_100.md`](AUDIT_100.md),
> [`PARITY_GAPS.md`](PARITY_GAPS.md) and [`PORT_PLAN_100.md`](PORT_PLAN_100.md).
> Where an old open question conflicts with those documents, the audit wins.

This page separates what has already been investigated from what still needs a
spike, a build, or hardware. It exists because several conclusions in the plan
are research results, not proven code.

Implemented since this page was written: native hardening (`Swkbd` preset/guide,
tabletop touch, `appletMainLoop`, exit mode, focus pause), Companion 4A
(`ui_kit` + `pd_core_ui`) and Companion 4B (native `L3` pause menu). Their
hardware validation is still open.

## Research already done

| Area | Result | Where it is recorded |
|---|---|---|
| Platform frontend audit | 3DS, Linux, Windows, macOS, mkxp-z, Oracles, and the app were inspected for reusable C/C++ | `REUSE.md` |
| Fulldex feature audit | CHEATS, TRADE SAVES, PAL PARK, POKÉ TRANSFER, SET COVER, ADD TO HOME, PKSM-Core | `REUSE.md`, `PENDING.md` |
| Emerald NX native audit | Lifecycle, tabletop touch, title-takeover exit, clocks | `NATIVE_SWITCH.md` |
| mkxp-z native audit | `Swkbd` preset/cancel, touch, `appletMainLoop`, CPU boost | `NATIVE_SWITCH.md` |
| Oracles native audit | `ui_anim.c` (MIT), pause/file-dialog patterns | `REUSE.md` |
| Launcher typography | PixelSmall default, PixelOperator option, Atkinson reading-only | `LAUNCHER_UI.md` |
| Launcher layout | Classic pixel-art library vs modern dual-screen media page | `LAUNCHER_UI.md` |
| Launcher 1:1 audit | Header, pills, cards, game menu, tools, settings, landscape | `LAUNCHER_AUDIT.md` |
| Landscape | Android wide rail vs tall bottom bar; Switch is always wide, so the left rail is required | `LAUNCHER_AUDIT.md`, `ANDROID_PARITY.md` |
| Android feature audit | Full `app/` inventory: launcher, Quick Menu, HUD, settings, tools, missing engines | `ANDROID_PARITY.md` |
| Current NRO | Build, symbols, hashes, committed state | `DONE.md`, `HARDWARE_TEST.md` |

## Research still open

### P0 - needed before or during the first hardware test

| Question | Why it matters | Next step |
|---|---|---|
| Does `Swkbd` show the guide text on hardware? | The `GuideText` + preset change is implemented | Test handheld/tabletop/dock and read `[swkbd]` |
| Does `Swkbd` work in applet mode and title takeover? | The NRO can be launched either way | Test both; log the `Result` |
| Does the NRO exit cleanly from title takeover? | `__nx_applet_exit_mode = 1` is now defined | Test exit and HOME |
| Is `appletMainLoop()` already called by SDL? | An explicit call is now in `events()` | Test that HOME/exit still work |
| Does touch work in tabletop after the `!= Console` change? | The fix is implemented | Test handheld, tabletop, and dock |
| Does `fsdevMountSdmc()` need to be explicit? | The port works today, but SDL/romfs may be providing it | Test file access from a clean boot; add if needed |
| Does the clock restore on exit and focus loss? | A stuck boost affects heat/battery | Read `[clock]` logs before/after HOME and exit |

### P1 - needed before the related feature

| Question | Why it matters | Next step |
|---|---|---|
| Does PKSM-Core build inside PokeDaisy's CMake with devkitA64? | It is C++20, uses `std::filesystem`, embedded data, and a large source tree | Build a minimal `pokemonhub` static library; measure NRO size and startup |
| Does `PokemonHub` read the save formats/languages we need? | Gen 3–7, hacks, and language variants differ | Test with real saves; check read-only hacks and transfer rules |
| Does `HubLink` work on libnx? | Local UDP/TCP and the online relay use POSIX sockets/libcurl | Build and test local host/join first, then relay; confirm `EnsureNetwork` |
| Can `stb_image` replace/augment `cover_png.c`? | SET COVER needs JPG as well as PNG | Add `stb_image`, compile with `PD_STATIC_CORE`, test large/corrupt images |
| Does the cover picker fit the Switch UI? | No system file dialog; dedicated folder only | Prototype `covers/` list with thumbnails and controller/touch |
| Does `ui_anim.c` integrate with SDL ticks? | It expects a monotonic millisecond clock | Port the two curves/tween, use `SDL_GetPerformanceCounter` |
| Is the 1280x720/1920x1080 launcher fast enough? | Full-screen ARGB, TTF cache, Glass, animated backdrop | Profile on hardware; cache static layers, redraw only dirty regions |

### P2 - large spikes

| Question | Why it matters | Next step |
|---|---|---|
| Can melonDS run on Switch with JIT/fastmem/deko3D? | DS support is a separate core and a large NRO | Spike the core, memory, GPU, audio, touch; measure size and speed |
| Can `pk_link.c` run 2–4 GBA cores at 60 fps? | Link play needs several cores and lockstep | Build a 2-game spike first, then 4; measure CPU and audio |
| Can ADD TO HOME forwarders be shipped? | NCA generation and sigpatches are required | Check assets, title IDs, install flow, and legal/visibility |
| Should Gen 4/5 editing use PKSM-Core or Kotlin logic? | PokeDaisy has Kotlin Gen 4/5; Fulldex has C++ | Compare coverage, size, licence, and maintenance |
| Is online co-op transport feasible? | Kotlin transport is not on Switch | Out of scope until a Switch transport is chosen |

### P3 - optional / not researched deeply

| Area | Status |
|---|---|
| Fulldex's wider expansion roadmap (fast-forward music, GBA widescreen patches, following Pokémon, day/night, player looks, shaders, DS widescreen) | Not included in this plan; it is a separate parity audit |
| ScreenScraper/media pipeline | Not researched; local media first |
| RetroAchievements on Switch | No backend in the current NRO; Fulldex has a libcurl/socket reference |
| Cloud saves | Not researched; out of scope |
| macOS/Windows/iOS ports | Reviewed only as reference; not targets |
| `n3ds` JNI | Not relevant to the native Switch UI |
| Full Android Compose animation parity | Only durations/easings are noted; no frame-by-frame audit |

## Caveats

- The line numbers in `LAUNCHER_UI.md` and `LAUNCHER_AUDIT.md` come from the
  current `app/` tree. Recheck them if `app/` changes before implementation.
- A code-level conclusion is not a hardware result. The P0 table exists to
  close that gap.
- "Fulldex has it" means the code exists and is buildable with its flag; it does
  not mean the feature has been tested inside PokeDaisy.
