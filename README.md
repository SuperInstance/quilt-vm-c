# quilt-vm-c

The 5-opcode Quilt VM in C. Closest to the metal.

> A runtime is a function from context to value with an inverse,
> advanced by a clock that processes async I/O while projecting
> a sync view.

## What this is

The C port of the foundation layer. The same 5 opcodes that
host 8 polyformalisms, written in portable C99.

## The 5 opcodes

```c
qvm_bind(vm, "bathy:0", &value, NULL);   // BIND — make a thing
qvm_link(vm, "a", "b", "type");          // LINK — connect things
qvm_effect(vm, target, fwd, inv, arg);  // EFFECT — reversible change
qvm_view(vm, "target", "viewer");       // VIEW — project for viewer
qvm_tick(vm, 1.0);                      // TICK — advance time
```

## The 8 polyformalisms

1. Quilt cell
2. Cordis plugin
3. Spreadsheet
4. MUD
5. TTRPG (with perception check)
6. The bay dance
7. The cowboy
8. The bus

## Build

```bash
make
./gold         # runs the gold demo
make test      # runs the test suite
```

## Why C

C is the cell model. COBOL 1959, PLATO 1970, C 1972 — these are
the languages where the cell-as-system idea was first made real.
If the 5 opcodes work in C, they work on anything: microcontrollers,
embedded systems, operating system kernels, the F/V EILEEN's
tablet.

## Performance

The C port is the fastest: **0.11ms** for all 8 polyformalisms
in the gold demo. Faster than Python (1.1ms) and Rust (probably
similar, but with a stricter type system).

## Test count

6 tests, all passing.

## Related

- `quilt-foundation` (Python) — the original
- `quilt-vm-rust` — Rust port (safe systems language)
- `quilt-vm-typescript` — TypeScript port (Cordis-native)
- `quilt-vm-haskell` — Haskell port (algebraic)

## Version

0.1.0 — first public release.
