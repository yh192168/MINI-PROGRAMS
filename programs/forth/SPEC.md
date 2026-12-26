# Tiny Forth v0.1

- Space-separated decimal integer literals push onto a bounded data stack.
- Words: `+`, `-`, `*`, `/`, `DUP`, `DROP`, `SWAP`, `.`.
- Integer arithmetic uses signed 32-bit values; division truncates toward zero.
- Stack underflow/overflow, malformed literals, division by zero, and unknown words fail.
- No dictionary compiler, return stack, control structures, input/output device model, or interactive REPL yet.
