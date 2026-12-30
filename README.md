# 📅 Holiday Theme Switcher

![Holiday Theme Switcher preview](HolidayThemeSwitcher-README.png)

Switch between seasonal Beat Saber menu environments instantly, or let the calendar select a theme automatically.

Based on the fantastic Christmas Mod by Vcmikuu and CatsaCode.

Note: Development assisted with use of A.I. Please support talented artists and coders whenever possible.

**Public release:** Beat Saber 1.47.0 (1.47.0_38915), Meta Quest 3, Scotland2 — Holiday Theme Switcher v1.0.0

## Themes

- **Default 🎮** — Beat Saber's standard menu appearance and soundtrack.
- **Halloween 🎃** — Happy Halloween! Transform your Beat Saber menu into a spooky graveyard with falling autumn leaves.
- **Thanksgiving 🦃** — Transform your Beat Saber menu with golden harvest lighting, seasonal decorations, and gently falling leaves!
- **Christmas Eve ❄️** — Celebrate Christmas Eve on a peaceful, snowy alpine winter night.
- **New Years 🥂** — Transform your Beat Saber menu into a dazzling midnight celebration with colorful fireworks, falling confetti, and custom songs from your very own playlist!
- **Dynamic 📅** — Chooses the appropriate theme using the headset's local time and date.

### Dynamic calendar

| Dates | Theme |
| --- | --- |
| February 1–September 30 | Default |
| October 1–31 | Halloween |
| November 1–30 | Thanksgiving |
| December 1–30 | Christmas Eve  |
| December 31–January 31 | New Years |

Manual selections stay selected until changed. A saved original Christmas selection opens Christmas Eve. Dynamic mode rechecks the calendar while outside gameplay. At startup, seasonal lighting and song-preview effects wait for the main menu.

## Installation and use

1. Download the [public v1.0.0 QMOD for Beat Saber 1.47.0](https://github.com/Abomination2169/Holiday-Theme-Switcher/releases/download/v1.0.0-1.47.0/Holiday-Theme-Switcher-v1.0.0-Beat-Saber-1.47.0.qmod).
2. Install it on Beat Saber **1.47.0 Quest** with a compatible Scotland2 loader. Back up your existing mod setup before changing game versions.
3. **Disable standalone Halloween, Thanksgiving, Christmas, Christmas Eve, and New Year's theme mods** before using the switcher. They can compete for the same menu effects and audio.
4. Open **Holiday Theme Switcher** from the Beat Saber main menu, then choose a theme or **Dynamic**.

The selection is stored at `/sdcard/ModData/com.beatgames.beatsaber/Mods/SeasonalThemes/theme.txt`. A fresh installation with no saved selection currently starts in Halloween mode; choose Default or Dynamic to change it.

New Year's music uses **existing user-installed custom songs**; no custom-song audio is included. New Year's S-rank or higher clears play the stock results fireworks. Failed results stay quiet, and menu fireworks resume when results close.

## Build from source (Beat Saber 1.47.0)

The [Build Holiday Theme Switcher Quest QMOD workflow](.github/workflows/build-qmod.yml) is the canonical clean-build recipe. It builds on Ubuntu 24.04 with QPM2, CMake/Ninja, Python 3 and the Android NDK selected by `qpm2.json` (r30). It restores dependencies and retrieves the pinned seasonal decoration and audio assets. It does not require an existing QMOD to compile.

1. Check out `v1.0.0-1.47.0` for the released source or `port/1.47.0` for the ongoing 1.47.0 source.
2. Install QPM2 and the native build tools. Run the three asset-fetch steps in the workflow; the source checkout alone does not include every required asset.
3. Run the workflow's QPM2 dependency restore and header-path setup:
   
   ```bash
   qpm2 config symlink disable
   qpm2 restore
   for dep in beatsaber-hook bsml scotland2 custom-types; do
     root="extern/includes/$dep"
     if [ -d "$root" ] && [ ! -e "$root/shared" ]; then
       ln -s . "$root/shared"
     fi
   done
   ```

4. Compile and package the ARM64 mod:

   ```bash
   qpm2 qmod zip
   ```

5. Use the NDK's `llvm-strip` (or a compatible LLVM installation on PATH) for the final release-size package:

   ```bash
   python3 tools/strip-qmod-debug.py SeasonalThemes.qmod --strip-tool llvm-strip
   ```

The optimization removes only non-runtime DWARF debugging sections from the library inside the QMOD. The tool refuses to replace the archive if runtime ELF data or any other packaged file changes. It keeps the build ID and symbol table and leaves the unstripped build output available for debugging. The resulting `SeasonalThemes.qmod` is the installable package. The published asset uses the release filename above.

The workflow validates the manifest and produces a QMOD artifact from a clean checkout. Ordinary builds do not replace the public release. Exact binary reproduction is not guaranteed across toolchain or dependency-version changes.

## Source, licensing and credits

The combined source code is released under **GNU GPLv3 (GPL-3.0-only)**. Read [LICENSE](LICENSE) and [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md) for third-party code, assets, audio provenance, attribution, and outstanding verification items.

The project incorporates work derived from [Christmas Theme](https://github.com/vcmikuu/ChristmasTheme) by **laynia (vcmikuu)** and **CatsaCode**, with [GPLv3 reuse authorization and credit requirements](https://github.com/vcmikuu/ChristmasTheme/issues/1#issuecomment-6711835142), alongside [Halloween Theme](https://github.com/Abomination2169/Halloween-Theme), [Thanksgiving Theme](https://github.com/Abomination2169/Thanksgiving-Theme), and [New Year's Theme](https://github.com/Abomination2169/New-Years-Theme). Seasonal adaptations and switcher integration by **Abomination2169**, developed with AI assistance in 2026. This is not an official upstream Christmas Theme release.

**The `port/1.47.0` branch contains the public 1.47.0 source.** The `v1.0.0-1.47.0` tag identifies the released source; the 1.45.3 release remains separate.

This mod is for Beat Saber on Quest and is not affiliated with Beat Games or Meta.
