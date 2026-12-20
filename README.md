# afterhours template

A menu, settings, and tests against a pinned [afterhours](https://github.com/gabeochoa/afterhours). Rename `APP_NAME` in `src/app.h` first. It names the window and the save folder, so a copied game can't quietly share another game's saves.

```sh
git submodule update --init
make          # output/template.exe
make run
make test     # settings unit test + headless menu e2e
make check
```

`make test` writes captures to `output/screenshots/`, with the running script's name in the frame. E2E runs use the library's temporary roots, so they don't touch your settings. Add scripts under `tests/e2e/`; `E2EApp` already supplies the built-in and UI commands.

The template deliberately doesn't carry its own logging, profiler, input enum, settings format, or resource paths. Those live in the library now. `--profile` prints a frame summary on exit, and `ENABLE_PROFILING=0` compiles profiling out. Sample fonts, control images, shaders, and sounds stay under `resources/` for a new game to use or delete.

The makefile covers a native raylib build on macOS. Adopt the shared `tools/game.mk` from afterhours for web, Windows, and packaging once that work merges, rather than growing another copy of the build here.
