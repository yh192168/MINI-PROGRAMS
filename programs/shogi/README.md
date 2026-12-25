# Japanese Shogi

Status: active legacy project, retained from MINI-SHOGI.

The original source, test suite, optimization experiments, historical logs, and Git branches remain in their existing locations at the repository root: src/, tests/, bench/, docs/, and site/. They have not been moved or rewritten as part of the catalogue rollout, to avoid breaking existing builds and historical links.

The current experimental DOS assembly candidates are maintained on branch experiment/dos-com-100-byte. The 145-byte RAM-input move generator is a narrowly scoped pseudo-legal generator, not a complete Shogi opponent. Its exact conditions and measurements are recorded in the branch's development log and CI output.

Start with the root Makefile and the original development log at docs/development-log.md. A future migration can move the implementation under this directory once all CI paths, web pages, and release links can be updated atomically.
