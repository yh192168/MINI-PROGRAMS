# MINI-PROGRAMS — Verified Smallest Candidates v1.0.0

This release packages the smallest currently verified executable candidate for each implemented MINI-PROGRAMS project as of the source commit used by the release workflow.

## Included packages

- **Shogi — 145 bytes:** Intel 8086 DOS COM RAM-input pseudo-legal move generator.
- **Calculator — 880 bytes:** freestanding Linux x86-64 integer calculator.
- **Othello — 57 bytes:** Intel 8086 DOS COM legal-move selector. Also includes the 520-byte Linux binary-protocol profile.
- **Chess — 4,248 bytes:** freestanding Linux x86-64 FEN-to-UCI legal-move program.
- **Pong — 1,728 bytes:** freestanding Linux x86-64 terminal game versus CPU.
- **Standalone executable — 512 bytes:** PC-compatible BIOS boot sector. Includes direct-VGA and BIOS-teletype variants.

Every ZIP contains the measured executable, the corresponding source, project-specific test material, a build script, a manifest, and a checksum file. A combined archive contains all six packages.

## Important scope limits

The Shogi and Othello 8086 images are position-processing components, not complete playable board games. The Chess candidate does not implement full draw-history adjudication. The calculator is limited to one bounded expression. The standalone executable is a single BIOS boot-sector image; 512 bytes is the image size, not the instruction payload size. See each package's notes for exact preconditions and omitted functionality.

The candidates use different CPUs, binary formats, system interfaces, and feature sets. Their byte counts must not be interpreted as a like-for-like ranking or as official record standings.

## Reproducibility

The publication workflow rebuilds every artifact, runs its independent tests, asserts its expected size and SHA-256 digest, and only then assembles the release ZIPs. The release tag points to the source commit used for packaging.
