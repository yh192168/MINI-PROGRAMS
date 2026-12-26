# Program catalogue

Every project has its own proposed record scope, source, tests, and measurement conditions. “Prototype” means a reference implementation has started; it is not a Guinness-recognized record or necessarily a smallest executable yet.

| ID | Program | Category | Work directory | Current stage |
|---|---|---|---|---|
| shogi | Japanese Shogi | Board game | [shogi](shogi/README.md) | Active binary-size optimization |
| othello | Othello / Reversi | Board game | [othello](othello/README.md) | 54 B DOS COM selector / other interfaces |
| chess | Chess | Board game | [chess](chess/README.md) | Complete rules baseline; 4,184 B ELF optimization candidate |
| pong | Pong | Computer game | [computer-game/pong](computer-game/pong/README.md) | Playable terminal game; 1,608 B optimization candidate |
| calculator | Integer calculator | Utility | [calculator](calculator/README.md) | 540 B NASM ELF candidate; DOS COM comparison started |
| standalone-executable | BIOS bootable program | Bare metal | [standalone-executable](standalone-executable/README.md) | 512 B boot-sector baseline |
| tetris | Tetris | Computer game | [tetris](computer-game/tetris/README.md) | Playable terminal game; wall kicks and level progression |
| tic-tac-toe | Tic-Tac-Toe | Board game | [tic-tac-toe](tic-tac-toe/README.md) | Reference rules + tests |
| connect-four | Connect Four | Board game | [connect-four](connect-four/README.md) | Reference rules + tests |
| nim | Nim | Board game | [nim](nim/README.md) | Optimal single-pile strategy + tests |
| life | Conway's Game of Life | Cellular automaton | [life](life/README.md) | Fixed-board transition core + tests |
| maze-generator | Random Maze Generator | Algorithm | [maze-generator](maze-generator/README.md) | Seeded perfect-maze generator + connectivity tests |
| music-player | PC Speaker Music Player | Media | [music-player](music-player/README.md) | DOS PIT/speaker playback candidate + emulator test |
| image-viewer | Minimal Image Viewer | Media | [image-viewer](image-viewer/README.md) | PPM P6 parser + ANSI terminal renderer |
| web-server | Tiny HTTP Server | Network | [web-server](web-server/README.md) | Loopback-only one-request HTTP server + test |
| typing-game | Typing Game | Computer game | [typing-game](typing-game/README.md) | Accuracy/WPM scoring core + tests |
| sudoku | Sudoku | Puzzle | [sudoku](sudoku/README.md) | Validator + backtracking solver + tests |
| shooter | Arcade Shooter | Computer game | [shooter](shooter/README.md) | Abstract 10×10 arcade state machine + tests |
| password-generator | Password Generator | Utility | [password-generator](password-generator/README.md) | Unbiased alphabet selection core + tests |
| ocr | 3×5 Digit OCR | Computer vision | [ocr](ocr/README.md) | Fixed-font digit recognizer + tests |
| chat-ai | Tiny Chatbot | Artificial intelligence | [chat-ai](chat-ai/README.md) | Deterministic keyword chatbot; not an LLM |
| file-compressor | Lossless File Compressor | Data compression | [file-compressor](file-compressor/README.md) | RLE encoder/decoder + round-trip tests |
| operating-system | Minimal BIOS Monitor | Operating system | [operating-system](operating-system/README.md) | 512 B BIOS command-monitor prototype |

| gomoku | Gomoku | Board game | [gomoku](gomoku/README.md) | 15×15 five-in-a-row reference engine |
| checkers | Checkers | Board game | [checkers](checkers/README.md) | 8×8 men/kings movement and one-capture prototype |
| snake | Snake | Computer game | [snake](snake/README.md) | 20×20 grid state, growth and collision prototype |
| breakout | Breakout | Computer game | [breakout](breakout/README.md) | Paddle/ball/brick physics prototype |
| 2048 | 2048 | Puzzle | [2048](2048/README.md) | 4×4 slide/merge and score engine |
| minesweeper | Minesweeper | Puzzle | [minesweeper](minesweeper/README.md) | 9×9 seeded mine layout and reveal |
| brainfuck | Brainfuck | Virtual machine | [brainfuck](brainfuck/README.md) | Eight-command bounded bytecode interpreter |
| forth | Tiny Forth | Virtual machine | [forth](forth/README.md) | Integer stack-language interpreter |
| csv | CSV Parser | Parser | [csv](csv/README.md) | Quoted single-record parser |
| json | JSON Validator | Parser | [json](json/README.md) | Bounded recursive-descent syntax validator |
| base64 | Base64 | Codec | [base64](base64/README.md) | RFC 4648 encoder/decoder |
| crc32 | CRC-32 | Checksum | [crc32](crc32/README.md) | Tableless CRC-32/ISO-HDLC |
| sha256 | SHA-256 | Checksum | [sha256](sha256/README.md) | FIPS 180-4 one-shot hash core |
| chip8 | CHIP-8 | Virtual machine | [chip8](chip8/README.md) | 4 KiB VM core and monochrome display |
| regex | Tiny Regex | Parser | [regex](regex/README.md) | Literal/dot/star/anchors DP matcher |
| tiny-codecs | Tiny Integer Codecs | Codec | [tiny-codecs](tiny-codecs/README.md) | ULEB128 and ZigZag |

## Initial verification

Run the portable C reference tests project-by-project with each directory's Makefile. The new-project CI workflow also assembles and emulates the DOS PC-speaker and BIOS-monitor profiles.

The first milestone for each project is a readable, independently testable contract implementation. The next milestone is the smallest executable candidate under an explicit platform and I/O contract.

See [the project registry](registry.json), [record strategy](../docs/record-strategy.md), and [measurement policy](../docs/measurement-policy.md).
