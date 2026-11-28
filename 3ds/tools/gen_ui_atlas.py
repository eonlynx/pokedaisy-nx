#!/usr/bin/env python3
"""Regenerate the Switch UI atlases from the Android/Kotlin sources.

    python3 3ds/tools/gen_ui_atlas.py

- `gen_tool_icons.py` emits `linux/tool_icons.h`: the eight 32x32 TOOLS cards'
  row bitmaps, palettes and raw RGBA tiles (the runtime icon atlas).
- `gen_library_icons.py` emits `linux/library_icons.h`: LibraryIcons.kt and
  the Material core Edit/Delete/Home ImageVector paths.
- `gen_manual.py` emits `linux/manual_docs.h`: the real `docs/manual/`
  Markdown as offline DocsReader pages for the HELP screen.

The C renderer blits the RGBA atlas into pre-rendered tool-card surfaces; it
never loops over Kotlin strings or paints a tool pixel by hand.
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)

import gen_library_icons
import gen_manual
import gen_tool_icons


def main():
    gen_tool_icons.main()
    gen_library_icons.main()
    gen_manual.main()


if __name__ == "__main__":
    main()
