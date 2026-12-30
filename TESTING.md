# Holiday Theme Switcher — release candidate verification

Target: **Beat Saber 1.47.0_38915 on Quest 3**. Install the QMOD produced by the matching release-candidate build; disable the standalone seasonal mods.

## Headset smoke test

1. Start Beat Saber, press Continue, and open the main menu.
2. Open Holiday Theme Switcher and verify all six choices: Default, Halloween, Thanksgiving, Christmas Eve, New Years, Dynamic.
3. Switch between themes and verify that decorations, lighting, logo treatment, and music change without requiring a restart.
4. On each theme, interrupt menu audio with a song preview; after the preview, verify the prior menu soundtrack resumes at its previous position. Thanksgiving's gobble effect is separate.
5. Start an official map on Default and a custom map on a holiday theme. Return to the menu and check for crashes, missing menu music, and unintended effects during gameplay.
6. Verify Dynamic's date schedule, and that a manual choice remains manual.
7. For New Years, verify fireworks/confetti in the main menu; after a song they may remain absent on song selection until returning to the main menu (accepted for v1.0.0).
8. Check that standalone seasonal mods are not enabled concurrently.

## Release gate

A passing CI build validates compilation and package structure, **not** all headset behavior or third-party audio rights. Check [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md) and complete the maintainer's headset smoke test before replacing a public QMOD.

For the 1.47.0 release-size correction, CI additionally verifies that stripping debug information preserves the ELF program headers and runtime bytes, allocated sections, dynamic linking, build ID and all non-library archive members. The maintainer confirmed the optimized public QMOD works on the headset. Future code changes still require a fresh smoke test.
