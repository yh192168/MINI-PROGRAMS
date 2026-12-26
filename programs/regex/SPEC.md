# Regex Engine v0.1

- Byte-oriented matching.
- Operators: literal bytes, '.' for any byte, '*' for zero or more repetitions of the preceding atom, '^' start anchor, '$' end anchor.
- No groups, alternation, character classes, escapes, or Unicode grapheme handling.
- Invalid leading/repeated '*', excessive pattern size, or allocation failure returns an error.
- Matching uses polynomial-time dynamic programming rather than exponential backtracking.
