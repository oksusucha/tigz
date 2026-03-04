# AGENTS.md

Custom compression format "tigz" — C reference implementation (`libtigz`).
Full project plan and roadmap: see `plan.md`.

## Build & Test
CMake + Make wrapper. Run everything through `make`.
```bash
make            # Release build
make test       # Debug build + ASan/UBSan + run tests
make bench      # Release build + run benchmarks
make coverage   # Debug build + gcov branch coverage
make clean      # Remove build directory
```

## Code Style

### Naming
- Public API: `tz_` prefix (e.g. `tz_compress`, `tz_create_context`)
- Internal functions: `tz__` double underscore (e.g. `tz__match_find`)
- Types: `tz_xxx_t` (e.g. `tz_context_t`)
- Constants/macros: `TZ_` (e.g. `TZ_MAX_BLOCK_SIZE`)

### Rules
- Max 300 lines per file. Split immediately if exceeded.
- Max 30 lines per function. Review and split if exceeded.
- No magic numbers. Name every constant.
- Error handling: `goto cleanup` pattern. No nested ifs.
- Public API functions require Doxygen comments.
- No global state. Inject memory allocation and I/O via context.
- All modules must be swappable via function pointer interfaces.

## Testing (SQLite-style)
We follow SQLite's testing philosophy: test code must exceed source code in volume.
Reference: https://www.sqlite.org/testing.html

### Test Frameworks
- **Unity** (`tests/unity/`) — TDD unit tests for public API. Use `tz_add_unity_test()` in CMake.
- **Custom harness** (`tests/harness/tz_test.h`) — anomaly tests (OOM, fuzz, boundary). Use `tz_add_harness_test()` in CMake.
- **Private tests** (`tests/private/`, submodule) — deep coverage, regression, fuzz corpus. Runs in tigz-th CI.

### Hard Rules
- 100% branch coverage. No exceptions.
- Every bug fix requires a regression test before it is considered done.
- Test code must always be larger than source code (measure with KSLOC).

### Required Test Categories
1. **Unit tests** — every public API function and every internal module
2. **Anomaly tests** — OOM (simulated malloc failure), I/O errors, corrupt input
3. **Fuzz tests** — malformed compressed data, truncated streams, random bytes
4. **Boundary value tests** — max block size, compression levels 1 and 19, zero-length input, single-byte input
5. **Round-trip tests** — compress then decompress, verify byte-for-byte identical output
6. **Regression tests** — one test per bug, never deleted

### Future (as project grows)
- Mutation testing — verify every branch affects output
- Multiple independent test harnesses (like SQLite's 4 harnesses)

### Dynamic Analysis
- Run tests under Valgrind before every release.
- Compile with `-fsanitize=undefined,address` during CI.
- Use `assert()` liberally for preconditions and invariants.

## Progress Tracking
Update `PROGRESS.md` after every step. Do not proceed to the next step until documented.
