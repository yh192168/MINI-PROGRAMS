# Password Generator v0.1

- Alphabet: 62 ASCII characters (A–Z, a–z, 0–9).
- Input: random bytes from an OS cryptographic random source.
- Mapping: reject bytes 248–255, then map the remaining byte modulo 62, avoiding modulo bias.
- If the supplied random buffer cannot produce the requested length, generation fails rather than silently using weak fallback entropy.
- This reference core does not claim password-strength certification; the entropy source and exact length must be reported.
