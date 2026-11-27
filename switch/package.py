#!/usr/bin/env python3
"""Package the PokeDaisy Switch NRO for the SD card.

    python switch/package.py [--build DIR] [--out DIR]

The archive unpacks at the SD card's root, so the app lands in sdmc:/switch/pokedaisy/. It carries no games, ROMs,
saves or other copyrighted data.
"""

import argparse
import re
import shutil
import sys
import zipfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
APP = ROOT / "switch"


def version() -> str:
    text = (ROOT / "app" / "build.gradle.kts").read_text(encoding="utf-8")
    match = re.search(r'versionName\s*=\s*"([^"]+)"', text)
    return match.group(1) if match else "dev"


def copy_tree(src: Path, dst: Path) -> None:
    shutil.copytree(src, dst, dirs_exist_ok=True)


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--build", type=Path, default=ROOT / "build-switch")
    parser.add_argument("--out", type=Path, default=ROOT / "dist")
    args = parser.parse_args()

    nro = args.build / "pokedaisy-switch.nro"
    if not nro.is_file():
        print(f"Missing {nro}; build with: cmake --build {args.build}", file=sys.stderr)
        return 1

    ver = version()
    stage = args.out / "PokeDaisy-NX"
    app_dir = stage / "switch" / "pokedaisy"
    if stage.exists():
        shutil.rmtree(stage)
    app_dir.mkdir(parents=True)

    shutil.copy2(nro, app_dir / "pokedaisy.nro")
    shutil.copy2(APP / "PACKAGE_README.txt", app_dir / "README.txt")
    shutil.copy2(ROOT / "LICENSE", app_dir / "LICENSE")
    shutil.copy2(ROOT / "NOTICE", app_dir / "NOTICE")
    copy_tree(APP / "LICENSES", app_dir / "LICENSES")
    (app_dir / "SOURCE.txt").write_text(
        "PokeDaisy NX source: https://github.com/eonlynx/pokedaisy\n"
        "Based on PokeDaisy by Lidor Itzhari: https://github.com/lidor30/pokedaisy\n",
        encoding="utf-8",
    )

    roms = app_dir / "roms"
    roms.mkdir()
    (roms / "README.txt").write_text(
        "Put your legally obtained Game Boy, Game Boy Color and Game Boy Advance ROMs in this folder.\n"
        "PokeDaisy does not include, download or provide games.\n",
        encoding="utf-8",
    )

    archive = args.out / f"PokeDaisy-NX-v{ver}.zip"
    if archive.exists():
        archive.unlink()
    with zipfile.ZipFile(archive, "w", zipfile.ZIP_DEFLATED) as z:
        for path in sorted(stage.rglob("*")):
            if path.is_file():
                z.write(path, path.relative_to(stage))

    print(f"NRO:     {nro} ({nro.stat().st_size} bytes)")
    print(f"Package: {archive} ({archive.stat().st_size} bytes)")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
