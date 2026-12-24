# AGENTS.md

Guidance for coding agents working in this repository.

## Repository snapshot

- Language: [Blood](https://github.com/anomalyco/blood), pinned in `package.blood` and `mise.toml`. It is pre-alpha and changes between releases, so update both pins together.
- App type: terminal UI CLI (`snav`) for symbol navigation, on macOS, Linux and Windows, each on amd64 and arm64.
- Dependencies: none. `deps` in `package.blood` stays empty: use `std`, not Blood's other packages.
- Entrypoint: `src/main.blood`.
- Tests: `src/*_tests.blood`.
- Task runner and pinned toolchain: `mise.toml`.

Learn the language with `blood guide`, `blood guide <topic>`, and `blood map --sig 'std.text.*'`.

## Layout

Every file is in `namespace snav`.

- Scanning: `scan` (the threads that walk and search), `plan` (what they do next, and in what order results are listed), `ignore` (`.gitignore` rules), `declarations` (which lines count), `regex` and `unicode_data` (`--pattern` and keys), `files` (safe reading), `key` (a line's name), `semantic` (its rank), `cache` (the saved index).
- Ranking: `fuzzy` (one text), `index` (all candidates).
- Colour: `lang` (which language), `highlight` (the lexer), `theme` and `theme_data`.
- Interface: `app` (state and keys), `view` (drawing), `text` (cells), `field` (the query), `keys` (decoding input), `screen` (the terminal), `console` (the Windows one).
- Program: `main`, `options`, `actions` (editor and clipboard), `clipboard` (the Windows one), `update`.
- `tools/clang`: the linker driver Blood uses; it adds `tools/intel-stat.c` to programs for Intel Macs. `tools/release-build`: release archives; Windows is cross-built on Linux.
- `bin/`, `dist/`, `.blood/`: build output, not tracked.

## Commands (repo root)

```bash
mise install                        # one-time setup
mise run snav -- --root .           # build and run
mise run ci                         # check, lint and test, as CI does
mise run check | lint | test
mise run bench
SNAV_BENCH_ROOT=/path/to/llvm mise run bench-repo
mise run build                      # bin/snav
mise run link                       # install to ~/.local/bin

mise x -- blood test src/regex.blood                      # tests beside one file
mise x -- blood test -k "ignore rules"                    # tests by name
mise x -- tools/release-build 0.0.0 linux-amd64           # a release archive
```

Do not run two `blood` commands at once in one checkout: they share the store in `.blood/`.

## Behavior that must hold

- Ignore rules, regular expressions and match positions follow ripgrep. Compare with `rg` when you change `ignore`, `regex` or `scan`.
- `is_declaration`, `is_config_entry` and `word_key` are hand-written versions of `DECLARATION_PATTERN`, `CONFIG_PATTERN` and `KEY_PATTERNS`. Change both together; tests compare them on random lines.
- Candidates are listed by path, sources before configuration, whatever order threads finish in.
- Bump `CACHE_MAGIC` when `ScanConfig`, `Index` or a type inside them changes shape.
- A search puts only its best `SORTED_HITS` in order. Call `Index.sort_window` before reading others by position.
- Values are freed at their last use. `exit_holding` borrows the app so that quitting does not wait for that.
- Tests do not run on Windows: Blood has no compiler for it. CI only builds it. Try changes to `console`, `clipboard`, `screen` or `actions` there by hand or under Wine.
- Paths inside snav use `/`, on Windows too. `cmd.exe` gets no argument it would act on: file names come from the repository.
- File contents never reach the terminal unescaped: draw through `Row` and `glyphs`.

## Style

- Follow `blood guide style` and `blood guide naming`, and keep `blood lint` free of findings.
- Mark items `pub` when another file uses them, else `priv`.
- Keep I/O in functions whose `needs` says so, and pass everything else as values.
- Reuse buffers in per-line code; a scan calls it millions of times.
- Return failures with context for the user. Errors go to stderr with a non-zero exit status.

## Checklist before finishing

- Add or update tests when behavior changes.
- Run `mise run ci`. Run `mise run bench` for performance-sensitive changes.
- If flags change, update `FLAGS` in `src/options.blood`, its tests and `README.md`.
