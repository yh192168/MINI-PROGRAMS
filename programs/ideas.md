# Guinness-oriented minimum-program ideas

Maintainer: YH192-Studio.

## Final objective

Each project is intended to become a separate Guinness World Records submission. The title, exact scope, measurement method and evidence requirements must be approved by Guinness before an attempt is described as official.

| No. | Project | Minimum required function | Difficulty | Status |
|---:|---|---|:---:|---|
| 1 | 世界最小の電卓プログラム | 2つの符号付き整数と演算子を受け取り、四則演算を行う。ゼロ除算とオーバーフローの扱いを定義する。 | ★★☆☆☆ | 予定 |
| 2 | 世界最小のテトリスプログラム | 7種類のテトリミノの移動・回転・落下、衝突、固定、行消去、ゲームオーバーまで実装する。 | ★★★★☆ | 予定 |
| 3 | 世界最小の迷路生成プログラム | 指定seedから連結した完全迷路を生成し、任意の2地点間に経路が1つだけ存在することを検証する。 | ★★★☆☆ | 予定 |
| 4 | 世界最小のチェスプログラム | 標準チェス局面から合法手を返し、最終的には承認されたルール範囲の対局を完了できる。 | ★★★★★ | 開発中 |
| 5 | 世界最小の音楽再生プログラム | 内蔵した音符列を指定した音程・長さで再生する。出力デバイスと曲データも明記する。 | ★★★☆☆ | 予定 |
| 6 | 世界最小の画像表示プログラム | 最初はPGM P5画像を読み込み、指定フレームバッファへ全画素を表示する。 | ★★★☆☆ | 予定 |
| 7 | 世界最小のWebサーバープログラム | HTTP GET / を受け、構文的に正しいHTTP応答と固定ページを返す。TCP/IPカーネル依存を開示する。 | ★★★★☆ | 予定 |
| 8 | 世界最小のタイピングゲーム | 固定文を表示し、入力時間・WPM・文字正確率を計測して表示する。 | ★★☆☆☆ | 予定 |
| 9 | 世界最小の数独プログラム | 一意解を持つ数独を生成し、入力・矛盾検査・完成判定を行う。 | ★★★★☆ | 予定 |
| 10 | 世界最小のシューティングゲーム | プレイヤー移動、抽象的な弾、移動ターゲット、当たり判定、得点、ラウンド終了を実装する。 | ★★★☆☆ | 予定 |
| 11 | 世界最小のパスワード生成プログラム | OSの暗号学的乱数を使い、偏りのない文字選択で指定長のパスワードを生成する。 | ★☆☆☆☆ | 予定 |
| 12 | 世界最小の文字認識プログラム | 5×7または8×8の固定モノクロ字形セット（英大文字・数字）を画像から認識する。字形データも計測に含める。 | ★★★★★ | 予定 |
| 13 | 世界最小のチャットAIプログラム | 小型ローカル言語モデルで応答し、モデル重みを含めたサイズと固定評価セットを公開する。 | ★★★★★ | 予定 |
| 14 | 世界最小のファイル圧縮プログラム | 任意バイト列を可逆圧縮・展開し、復元ファイルが入力と完全一致する。 | ★★★★☆ | 予定 |
| 15 | 世界最小のオペレーティングシステム | x86で起動する完全なイメージを作り、キーボード入力を受けて画面にエコーする。 | ★★★★★ | 予定 |

**Additional project: Smallest standalone executable.** One native executable file with no interpreter, dynamic loader, shared libraries or user-space runtime; the first test prints `Y` and exits. The Linux kernel syscall ABI is allowed and disclosed. This is not a bare-metal program and is distinct from the Minimal OS project.

## Record-definition requirements

- Count the complete delivered executable, including headers, code, embedded data and required launch metadata.
- Disclose CPU, OS, ABI, executable format, loader, firmware, kernel services, libraries, drivers, toolchain and build flags.
- Include models, fonts, images, sound data and assets if the executable needs them.
- Keep reference implementations and independent tests. Every optimized candidate must pass the same behavior contract.
- Separate full games, rules engines, move selectors, terminal programs, static executables and bootable OS images; never compare unlike scopes as equal.
- Ask Guinness to approve the title and evidence rules. None of these proposed titles is currently certified.

## Development priority

1. Finish the Shogi 100-byte DOS COM experiment and keep the playable Shogi engine as a separate profile.
2. Minimize Othello and Chess legal-move opponents under explicit rule contracts.
3. Minimize complete interactive games (Pong and first-person maze).
4. Verify the standalone executable baseline, then implement calculator, maze generator and password generator as compact validation projects.
5. Pursue Tetris, Sudoku, music, image, Web, typing and shooting-game candidates.
6. Treat OCR, Chat AI and a bootable OS as separate high-complexity projects requiring carefully bounded claims.

See `registry.json` for statuses and paths. The website's Record Ideas page presents this catalogue to visitors.
