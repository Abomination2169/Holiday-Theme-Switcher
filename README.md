# 📅 Holiday Theme Switcher

![Holiday Theme Switcher preview](HolidayThemeSwitcher-README.png)

Switch between seasonal Beat Saber menu environments instantly, or let the calendar select a theme automatically.

Based on the fantastic Christmas Mod by Vcmikuu and CatsaCode.

Note: Development assisted with use of A.I. Please support talented artists and coders whenever possible.

**Port target:** Beat Saber 1.47.0 (Quest; test build only)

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

1. For this port, download the **test QMOD** from the `port/1.47.0` branch's GitHub Actions artifact. It is not a public release.
2. Install it only on a separately backed-up Beat Saber **1.47.0 Quest** test setup with a compatible Scotland2 loader.
3. **Disable standalone Halloween, Thanksgiving, Christmas, Christmas Eve, and New Year's theme mods** before using the switcher. They can compete for the same menu effects and audio.
4. Open **Holiday Theme Switcher** from the Beat Saber main menu, then choose a theme or **Dynamic**.

The selection is stored at `/sdcard/ModData/com.beatgames.beatsaber/Mods/SeasonalThemes/theme.txt`. A fresh installation with no saved selection currently starts in Halloween mode; choose Default or Dynamic to change it.

New Year's music uses **existing user-installed custom songs**; no custom-song audio is included. New Year's S-rank or higher clears play the stock results fireworks. Failed results stay quiet, and menu fireworks resume when results close.

## Source, licensing and credits

The combined source code is released under **GNU GPLv3 (GPL-3.0-only)**. Read [LICENSE](LICENSE) and [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md) for third-party code, assets, audio provenance, attribution, and outstanding verification items.

The project incorporates work derived from [Christmas Theme](https://github.com/vcmikuu/ChristmasTheme) by **laynia (vcmikuu)** and **CatsaCode**, with [GPLv3 reuse authorization and credit requirements](https://github.com/vcmikuu/ChristmasTheme/issues/1#issuecomment-6711835142), alongside [Halloween Theme](https://github.com/Abomination2169/Halloween-Theme), [Thanksgiving Theme](https://github.com/Abomination2169/Thanksgiving-Theme), and [New Year's Theme](https://github.com/Abomination2169/New-Years-Theme). Seasonal adaptations and switcher integration by **Abomination2169**, developed with AI assistance in 2026. This is not an official upstream Christmas Theme release.

**The `port/1.47.0` branch is experimental.** Its QMOD is a test artifact only; the 1.45.3 release branch, release tag, and published QMOD remain unchanged. Use the exact branch/commit corresponding to any test artifact. The workflow retrieves assets from pinned upstream commits at build time.

This mod is for Beat Saber on Quest and is not affiliated with Beat Games or Meta.
