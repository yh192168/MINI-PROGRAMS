# AttoChess 272-byte runtime regression

This test directory holds a reproducible runtime-validation harness for the 272-byte DOS COM baseline.

## Re-run

From this directory:

```sh
mkdir -p build/attochess
nasm -f bin -w+error -o build/attochess/ATTOCHES.COM AttoChess.asm
nasm -f bin -w+error -o build/attochess/ATTOCHES-272-zero-floor.COM legacy/AttoChess-272-zero-floor.asm
python3 -m venv .venv
. .venv/bin/activate
python -m pip install unicorn==2.1.4
python tools/validate_search.py
```

The harness reconstructs a 274-byte control from the current candidate, runs 3,584 pawn-predicate combinations, compares 20 single-move inputs and three two-move sequences, checks the known stopping regression, and tests 100 deterministic synthetic positions at search depth 3. It checks selected moves against a separate reduced-rule generator and verifies speculative search restores the board.

The Python harness is copied from the upstream MIT-licensed AttoChess project; the upstream source and complete copyright/license notices are retained in `AttoChess.asm` and `legacy/AttoChess-272-zero-floor.asm`.

## Evidence limits

This is a differential regression harness for AttoChess's declared reduced-rules behavior. Its synthetic positions are not all FIDE-legal positions; its DOS interrupt model preserves the registers expected by the program; it does not establish complete chess legality, increased playing strength, or global byte minimality. AttoChess omits castling, en passant, promotion, full check/checkmate adjudication, and complete move validation.
