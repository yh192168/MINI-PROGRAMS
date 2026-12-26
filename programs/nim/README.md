# Nim

A normal-play Nim move solver with a readable reference implementation and a freestanding Linux x86-64 protocol executable.

## Behavior contract

- Input: one byte pile count (1–32), followed by one byte per pile (0–255 stones).
- Output: two bytes, pile index and number of stones to remove.
- The solver uses the XOR (nim-sum) strategy. If the position is winning, it selects the first pile that can be reduced to make the nim-sum zero. If the nim-sum is zero, it makes the first legal one-stone move.
- Terminal output is `FF 00`; malformed input is `FF FF`.

The reference API also applies moves and validates pile counts and removal ranges.

## Build and test

```sh
make -C programs nim-build
make -C programs nim-tiny-build
make -C programs nim-test
```

No size-record claim is made until the complete executable is measured by CI and all protocol cases pass.
