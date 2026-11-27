# Contributing (`IMOQ` Super-ROM Branch)

This branch builds the unified 4-in-1 `.hack//IMOQ` PlayStation 2 Super-ROM (`build/IMOQ.iso`) from the Quarantine engine baseline using a modern `ps2dev` GCC 15.2 / C++20 R5900 toolchain. Matching retail MWCC codegen is **not** a goal on this branch.

- Commit source and configuration only. Never commit disc images (`*.iso`), downloaded toolchains (`tools/toolchain/`), or generated outputs (`build/`, `assets/`).
- Place retail US discs in the repository root as `infection.iso`, `mutation.iso`, `outbreak.iso`, and `quarantine.iso`.
- After code or build changes, run `python configure.py` (if `config/layout.toml` or `configure.py` changed), `ninja`, `ninja iso` (when shipping ISO changes), and `python tools/verify_superrom.py`.
- Keep C++20 code clean and idiomatic: avoid magic iteration counts (use `std::size` / `sizeof` / named constants), keep struct/class definitions at namespace/header scope rather than inside function bodies, and avoid MWCC-era artifacts (`#line`, `__MWERKS__`, `DroppedDouble`, obsolete `#pragma`, `FAKEMATCH`).
- Follow `.clang-format` (four spaces, Stroustrup braces, pointer stars with the type). Preserve binary data layouts and `static_assert(sizeof(...))` checks for save data, CCS streams, and PS2 hardware/overlay structures.
