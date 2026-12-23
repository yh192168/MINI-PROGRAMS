#!/usr/bin/env python3
"""Protocol tests when the referee validates board moves but not drops."""
from __future__ import annotations

import sys

from binary_protocol_test import reject_illegal_input, run_game


if __name__ == "__main__":
    engine = sys.argv[1] if len(sys.argv) > 1 else "./mini-shogi-trusted-board"
    run_game(engine)
    # The engine still validates hand availability and drop legality.
    reject_illegal_input(engine)
    print("Trusted-board-input binary protocol tests passed.")
