# Advent of Code

Solutions to [Advent of Code](https://adventofcode.com/), written in C, with some additional constraints:

- solve both of the puzzles in a single file with minimal duplicated code,
- be as fast as possible, including parsing (aiming for <1ms),
- fit in as few lines as possible while still maintaining style

Compile with `meson`:

```bash
meson setup build
meson compile -C build
```

Each solution prints its answers to stdout and the time taken after loading the input to stderr.

Check answers against `<year>/answer/d<day>.txt`:

```bash
meson test -C build
meson test -C build --suite 2025  # one year
meson test -C build 2025_d3       # one day
```

After adding a new day or year:

```bash
meson setup --reconfigure build
```

Check for memory errors and undefined behavior:

```bash
meson setup -Db_sanitize=address,undefined build-san
meson test -C build-san
```
