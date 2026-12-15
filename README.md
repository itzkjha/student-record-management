# Student Record Management

[![Verify](https://github.com/itzkjha/student-record-management/actions/workflows/verify.yml/badge.svg)](https://github.com/itzkjha/student-record-management/actions/workflows/verify.yml)

**C++17 · Doubly linked list · Validated console input**

A session-based record manager by Krishna Jha. It makes pointer ownership, bidirectional links and insertion sorting visible through a small command-line application rather than hiding them behind a database.

## What it does

Add, search, update, delete, display and sort records by ID. Duplicate IDs are rejected; GPA must be finite and between 0.0 and 4.0. Names accept valid UTF-8, with a 100-code-point limit and control-character rejection. Records exist only for the running session.

## Build and try

Requires a C++17 compiler and POSIX shell; no external libraries or CMake installation.

```sh
./build.sh
./build/student-record-management
SANITIZE=1 ./build.sh
```

The default compiler is Clang; `CXX=g++ ./build.sh` selects GCC, which was not the recorded local compiler. Use fictional records only. A genuine synthetic sorting result from earlier execution is:

```text
ID | Name | GPA
10 | Synthetic Alpha | 4.00
20 | Synthetic Updated | 3.50
30 | Synthetic Gamma | 3.00
Total records: 3
```

## Architecture and decisions

`src/main.cpp` drives the menu, `Input` validates text/numbers, and `StudentList` owns every node. Tail insertion follows a duplicate-ID search. Deletion repairs both links; insertion sort relinks whole nodes. Copy/move of the owning container is disabled.

See [four source-based diagrams and complexity](docs/architecture.md). Layout: `include/` interfaces, `src/` implementation, `tests/` harness, `docs/` technical notes.

## Verified behavior

Latest local Clang 21 build: **109 distinct assertions passed**, then the **same 109 passed under ASan/UBSan**. Zero compiler warnings, zero reported sanitizer errors and zero live nodes remained in the harness. This is bounded verification, not an exhaustive memory-safety guarantee. [Hosted CI passed](https://github.com/itzkjha/student-record-management/actions/runs/49537912559); detailed local and hosted evidence remains separate.

[Verification and commands](docs/verification.md) · [Coverage and unexecuted checks](docs/test-plan.md) · [CI](docs/ci.md)

## Scope and provenance

No file/database persistence, benchmark or allocation-failure guarantee is claimed. The six files were recovered from the submitted project report and verified with a fresh harness; original standalone files and the historical harness were not located. Existing lab-adaptation credits remain. See [provenance](docs/provenance.md), [attribution](THIRD_PARTY_NOTICES.md) and [license status](docs/license-status.md).

Author of original contributions: [Krishna Jha](https://github.com/itzkjha). Original contributions are [MIT licensed](LICENSE); third-party terms remain separate.

## Demonstration assets

[Rendered diagrams in light and dark themes](docs/diagrams.md). [Actual test output](assets/demonstrations/tests.txt) · [Synthetic interactive session](assets/demonstrations/synthetic-session.txt). These are text execution records, not terminal screenshots.

## Technical preview

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="assets/diagrams/cpp-list-dark.svg">
  <img src="assets/diagrams/cpp-list-light.svg" alt="Original doubly linked-list ownership diagram">
</picture>

[Actual supplementary session: duplicate IDs, invalid input and clean exit](assets/demonstrations/validation-session.txt).
