# Nim tiny protocol v1

Normal-play Nim. Input is `count` (1–32), followed by exactly that many unsigned one-byte pile sizes. Output is two bytes: `pile_index, take_count`. The returned move makes the nim-sum zero when a winning move exists; from a zero nim-sum position it removes one object from the first nonempty pile.

Terminal position: `FF 00`. Invalid input: `FF FF`. The interface is binary and does not include terminal rendering or interactive match history.
