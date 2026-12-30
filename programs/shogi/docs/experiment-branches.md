# Shogi experiment branch archive

Maintained by **YH192-Studio** in `MINI-PROGRAMS`.

This index inventories the preserved Git branches from the original MINI-SHOGI development and the current series migration. The branches are not disposable scratch files: each may contain a distinct source snapshot, optimization attempt, measurement, failed approach, or validation result. Preserve them even when they are larger or superseded.

## Verified mainline status

- Current mainline: `main`, under `programs/shogi/`.
- Current target: **100 bytes** (not achieved).
- Current smallest verified DOS COM candidate: **145 bytes**, NASM 3.01, RAM-input pseudo-legal board-move generator.
- Separate standard-start candidate: **209 bytes**, pseudo-legal board-move generator.
- Historical RAM-input measurement: **152 bytes** with the earlier NASM toolchain.
- None of these three small assembly candidates is a complete playable Shogi program or a Guinness-certified record.

## 2026-12-30 — isolated cross-architecture size follow-up

- Branch: [`experiment/z80-precomputed-target-scan-20261230`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/z80-precomputed-target-scan-20261230)
- Base: `experiment/shogi-mask-selector-20261230`; this work is isolated and is **not merged into main**.
- New verified components:
  - Z80 precomputed-target scanner: **9 B**, 71 oracle cases, CI [52687703490](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52687703490). It receives caller-expanded target addresses; not a move generator.
  - SM83 selected-source vector-list selector: **20 B**, 10 B code + 10 B data, 71 oracle cases, CI [52689583139](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52689583139).
  - DOS 8086 compact selector: **74 B** when entry DF=0, 71 oracle cases; 75 B version remains the DF-independent entry variant. CI [52688770796](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52688770796).
- Smallest tested complete text-only game: **3,872 B** Linux/i386 overlapped-header ELF32, SHA-256 `c925241707794dcb965454a24fbdcd70c887ca0b9b6e1ad35fce9dc45660c681`, Makefile plus size-matrix CI [52729740411](https://github.com/yh192168/MINI-PROGRAMS/actions/runs/52729740411). The conventional ELF32 fallback is **3,888 B**, SHA-256 `4d0be0afe76949b8ed028180431a0209ba7bd18341dc1f26114978400a2f203e`; x86-64 fallback is **4,128 B**, SHA-256 `94c71f4a35d0d1df163a903270ed4168276c8479dc170fc57df53f19f3459577`.
- The measurements are not interchangeable: each helper excludes caller work under a different ABI; none is a playable Shogi game. The 3,872 B Linux/i386 overlapped-header ELF32 is the smallest tested complete human-playable artifact; the 3,888 B conventional ELF32 and 4,128 B x86-64 profiles remain available.

The historical mainline summary below describes the repository state recorded when this branch archive was first assembled. It does not include, or imply acceptance of, the isolated 2026-12-30 follow-up branch above.

## Complete preserved branch inventory

GitHub returned 155 branch references across two pages on 2026-12-26. The commit SHA is included so each source snapshot can be identified even if a branch is later renamed.

- [`experiment/dos8086-11row-mailbox`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-11row-mailbox) — `b362856389f5d7667ce3f47f7c86abce56770d8d`
- [`experiment/dos8086-210-byte`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-210-byte) — `1964fe4c038279c2b95e93c6971202d9bfb342bb`
- [`experiment/dos8086-absolute-piece-pointers`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-absolute-piece-pointers) — `80369cf604c0250ab327e2f53883890713aabff9`
- [`experiment/dos8086-add-index-base`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-add-index-base) — `86bf9eb4096abf3f856cc329afd8a27902a81e5e`
- [`experiment/dos8086-add-pointer`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-add-pointer) — `169600cb2de5235ededbf9f5f576af2592219a5b`
- [`experiment/dos8086-add-si-bx`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-add-si-bx) — `452eaf777d715b5f14b2482b5a1f8ae900868cff`
- [`experiment/dos8086-back-rank-si-save`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-back-rank-si-save) — `4e70eab521300b9c8c8abab96a6e885baa774a9c`
- [`experiment/dos8086-black-fixed`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-black-fixed) — `f3460117cb12ab8d0d277b420f19e6bbe22d614e`
- [`experiment/dos8086-black-occupancy-bit-test`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-black-occupancy-bit-test) — `6d32fc4f110ddf42b5f0a908fb7e22315def7995`
- [`experiment/dos8086-black-only-init`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-black-only-init) — `af75aef7aade34f178e13be27592a89d6fa18a4a`
- [`experiment/dos8086-black-only-orientation-209`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-black-only-orientation-209) — `39d8f4229904f0bf11db8bf1fa8507aa68f2b407`
- [`experiment/dos8086-black-start-reduced-board`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-black-start-reduced-board) — `365763bd9e3bb9baa52a2deaccfaef8f62ec2304`
- [`experiment/dos8086-bp-cursor`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-bp-cursor) — `5cda50ed57bee819c1527651226d7f72c0396d14`
- [`experiment/dos8086-bp-scan-and-source`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-bp-scan-and-source) — `a5849b0a0c94f22e25716442f9727fd72d5acf3f`
- [`experiment/dos8086-bp-scan-pointer`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-bp-scan-pointer) — `19787a5b228e9c8be11e12be399948610199bfd9`
- [`experiment/dos8086-cbw-zero-extension`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-cbw-zero-extension) — `51d1892cc7ded0541116a0c49c815032e943908c`
- [`experiment/dos8086-cl-reloads`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-cl-reloads) — `794e5cda7a4954801d8697884e5a9ae174286c6b`
- [`experiment/dos8086-cl-repeat-counts`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-cl-repeat-counts) — `e8a1adccc9bdc79a19e9f20089faf59603ec8d14`
- [`experiment/dos8086-cl-scan-count`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-cl-scan-count) — `16203ed57505d1a79dfaea5e43a44fd12c514348`
- [`experiment/dos8086-cl-scan-setup`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-cl-scan-setup) — `f47d0fd2fd5f22e9787edfe49f82c2f366ef27df`
- [`experiment/dos8086-combined-lower-rows`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-combined-lower-rows) — `e86098e82677b117fc403aa8d9627972fd6ac247`
- [`experiment/dos8086-compact-mailbox`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-compact-mailbox) — `5bd57af56173dbbf484c940374ea3b46aaa9f34a`
- [`experiment/dos8086-copy-di-to-bp-early`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-copy-di-to-bp-early) — `2ef03bee53d1fed5b0db5bacce2142e211b157f3`
- [`experiment/dos8086-count-from-carry`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-count-from-carry) — `0e7ac2eac60966f972722f735c546a324818794a`
- [`experiment/dos8086-destination-only-output`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-destination-only-output) — `eb4775f00a6ee7219a3e19e5d549c3fb3c1a547b`
- [`experiment/dos8086-di-walk-initializer`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-di-walk-initializer) — `081c690174ddfe06140d208aa46fc373cc33a1f0`
- [`experiment/dos8086-direct-direction-branches`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-direct-direction-branches) — `e874a880ba2d4281b53e11a4e7176236e71226de`
- [`experiment/dos8086-direct-piece-offsets`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-direct-piece-offsets) — `94fb9173520ee7fc8d0fde8b2dd6c1a400a8f424`
- [`experiment/dos8086-direction-lsb-slide`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-direction-lsb-slide) — `1e7a799a1e1d5772df484e94b000c82bb2d63bf9`
- [`experiment/dos8086-early-state-clear`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-early-state-clear) — `ab73572b05e4f760b85416deae0f7e18d99eb43b`
- [`experiment/dos8086-entry-fallthrough`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-entry-fallthrough) — `b5fda3e1d2d797b803c813c57b91842b11d80462`
- [`experiment/dos8086-fallthrough`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-fallthrough) — `b549929b2a8fbe770f66f524b0e9ff7ed97e28d2`
- [`experiment/dos8086-fallthrough-movegen`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-fallthrough-movegen) — `f489a88d8328d31fc0c5617b14b1fd14709430e6`
- [`experiment/dos8086-final-empty-terminator`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-final-empty-terminator) — `b0b4d4c06f6a210375b5ba296d0cef7187428603`
- [`experiment/dos8086-fixed-30-move-output`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-fixed-30-move-output) — `0db1598f02a17b8648ec720f62bca7216eee5519`
- [`experiment/dos8086-inc-dec-square-test`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-inc-dec-square-test) — `6bd471814d4dc78ef310479ac795f53bfef84948`
- [`experiment/dos8086-init-bp-base`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-init-bp-base) — `c552c747d2d390c99065618270ec655d314fa6ff`
- [`experiment/dos8086-init-counter-byte-reg`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-init-counter-byte-reg) — `51397d999f723bc3a44f697ed0dbc4ff0adb654d`
- [`experiment/dos8086-init-order-di-carry`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-init-order-di-carry) — `2ef03bee53d1fed5b0db5bacce2142e211b157f3`
- [`experiment/dos8086-inverted-side-fill`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-inverted-side-fill) — `5c086fdc19a1c65db17c55734d830730ae25cc80`
- [`experiment/dos8086-known-piece-code`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-known-piece-code) — `d37b0fb200682f169c0219becf52cdde82631d14`
- [`experiment/dos8086-lodsb-directions`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-lodsb-directions) — `ec00396ab7416d24f97a9776b6b015bcbd2f9735`
- [`experiment/dos8086-loop-ray-count`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-loop-ray-count) — `0d60e34375bc8b863bb578811172565f618e398b`
- [`experiment/dos8086-low-counter`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-low-counter) — `077db63698f7a45c0fc9ccad3aa0c2e723de11d2`
- [`experiment/dos8086-min-state-init`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-min-state-init) — `df4b32f3491ce34555e585fd561a15792457b2e8`
- [`experiment/dos8086-move-class-collapse`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-move-class-collapse) — `6059efcdeb72910a8bb2e7111095cd65a35e05e4`
- [`experiment/dos8086-movegen`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-movegen) — `0999a0e6a2f87bb31890c7d5bcca4454a473cc3d`
- [`experiment/dos8086-msb-side-bit`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-msb-side-bit) — `facc6fb35efae14689cd7be56678c72d87324e9b`
- [`experiment/dos8086-negative-piece-codes`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-negative-piece-codes) — `af9573ec33bf979bc6999b55aa015810ef048c46`
- [`experiment/dos8086-no-capture-check-startpos`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-no-capture-check-startpos) — `f7d47191223a8734faaaead71d42bc10c870fb00`
- [`experiment/dos8086-no-cld`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-no-cld) — `c487ee8b82da31384b86873c1d3be9482e996da0`
- [`experiment/dos8086-no-white-orientation`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-no-white-orientation) — `a1e49cf82dfd352729a57f781450c5209a44159a`
- [`experiment/dos8086-no-zero-piece-entry`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-no-zero-piece-entry) — `0c792068ab65b80080e55fa884c550655b0ee75d`
- [`experiment/dos8086-offset-tail`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-offset-tail) — `629e88210289fbad3532a27217132ec1c0dbcb79`
- [`experiment/dos8086-omit-immobile-knight-data`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-omit-immobile-knight-data) — `1792f12b545b473bdffd9d4e516e9fba9685cea4`
- [`experiment/dos8086-or-occupancy-flags`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-or-occupancy-flags) — `3312a1320e890c518cf81b4f5164000af8fcfbf9`
- [`experiment/dos8086-output-after-board`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-output-after-board) — `7a9d8a66ea46c5eb77d97c2c7e8ddb92c4881c91`
- [`experiment/dos8086-output-in-board-tail`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-output-in-board-tail) — `8ce50c85cf17f144c9b686909b58df0e4aa1be0b`
- [`experiment/dos8086-output-in-bottom-guard`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-output-in-bottom-guard) — `a667303b39e10169f31bbe5a2c76cd903f1873ae`
- [`experiment/dos8086-packed-directions`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-packed-directions) — `fc7057dfc67385888f445c2932a9b0efa2f6351d`
- [`experiment/dos8086-page-relative-table`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-page-relative-table) — `45294daf5fbce3fc38c9e479bb462c4d3a3d932f`
- [`experiment/dos8086-poison-tail-memory`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-poison-tail-memory) — `06056e949f94ea75869ac363f7f7c3dd34545a09`
- [`experiment/dos8086-raw-signed-directions`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-raw-signed-directions) — `17bbd21b04bb8b46089cb84c01b4b2049c91909a`
- [`experiment/dos8086-ray-count-adc`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-ray-count-adc) — `2c48d364b9dfcee276527292a61ce47b789c8e94`
- [`experiment/dos8086-ray-count-carry`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-ray-count-carry) — `3e6418f3a95a811373305dab7d168a50ebfa620a`
- [`experiment/dos8086-ray-stop-at-sentinel`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-ray-stop-at-sentinel) — `a3d73edcef219c3fd46e7b2a83d39a04056fa163`
- [`experiment/dos8086-ray-via-blockers`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-ray-via-blockers) — `3df93bc4a2e592eabed32cf7e8c056104f0cc180`
- [`experiment/dos8086-register-optimized`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-register-optimized) — `30628f89aee0a49957ae7700366b0ba5bcc08fad`
- [`experiment/dos8086-return-di-endptr`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-return-di-endptr) — `f58a2e050c4ad20e5f0cb3e13dcc6bc7294584e0`
- [`experiment/dos8086-reuse-bp-init`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-reuse-bp-init) — `d9b0d6133acaa4efea42dc5ef83342e10569e9d6`
- [`experiment/dos8086-reuse-bp-scan-pointer`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-reuse-bp-scan-pointer) — `f41b42a1fb7c6f3f7fb27c422457f8e6544bd48e`
- [`experiment/dos8086-reuse-capture-flags`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-reuse-capture-flags) — `6c64bf4cb4417d2025158fc90e7f0c91d6d42a9e`
- [`experiment/dos8086-reuse-di-after-zero-fill`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-reuse-di-after-zero-fill) — `bc481dd5603e7da663ae3dcb77af0d72cde8b35e`
- [`experiment/dos8086-reuse-index-register`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-reuse-index-register) — `b1a9ec78d324d58c623da381f706fc7b15952405`
- [`experiment/dos8086-reuse-scan-si`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-reuse-scan-si) — `bfcbe693515f7c012672659986f152210a51124b`
- [`experiment/dos8086-reuse-si`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-reuse-si) — `4cdbbdba876c5a33f036b8d6fd4cf4edc1cc31e8`
- [`experiment/dos8086-reuse-si-backrank-prefix`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-reuse-si-backrank-prefix) — `358a2ccc279f47fb2f3ac98d1c46d28176b74af3`
- [`experiment/dos8086-sar-directions`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-sar-directions) — `4ab71dd45f85a3fdda9b56837a68eec351e75dab`
- [`experiment/dos8086-sbb-cx-ray-count`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-sbb-cx-ray-count) — `ac9fda18b3b0a1d505b2af620a36466f29a8e13e`
- [`experiment/dos8086-sbb-ray-count`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-sbb-ray-count) — `b9a810f0ad1bf073fd6cda20c8638d07ac593c71`
- [`experiment/dos8086-sbb-ray-length`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-sbb-ray-length) — `0559b04fdbe2186af724400b245c4a78629e42ca`
- [`experiment/dos8086-scan-xor-first`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-scan-xor-first) — `3b781dabf9124a05db6717562f7607ad419c9b3f`
- [`experiment/dos8086-sentinel-0f`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-sentinel-0f) — `04ad472c56621595102e5de1383490bab99ced5a`
- [`experiment/dos8086-sentinel-80`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-sentinel-80) — `b7ffd081ab1903c9cf58c12e39278bb3e2dc0e82`
- [`experiment/dos8086-sentinel-no-cmp`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-sentinel-no-cmp) — `e41d7b275a13461a9d95b32c9b055e4330b98e59`
- [`experiment/dos8086-share-pawn-lance-rays`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-share-pawn-lance-rays) — `8b7b1d2d588e24038f9152678ed9d6619d9c2bbf`
- [`experiment/dos8086-share-pawn-terminator`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-share-pawn-terminator) — `669aa420376d9174d19a5f956d8a179774d4cfc4`
- [`experiment/dos8086-share-start-direction-terminators`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-share-start-direction-terminators) — `02131d4c692423f1a2a57056de433b234dca6140`
- [`experiment/dos8086-shared-gold-king`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-shared-gold-king) — `bac72c8ad510d03427a698dd9d26a8acbbbdf794`
- [`experiment/dos8086-shared-silver-king`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-shared-silver-king) — `225f3024ad5ac82ac1a0f0b41f7a65e6e99d79da`
- [`experiment/dos8086-shared-slider-lists`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-shared-slider-lists) — `af54bd20b904bdc8e3dadb76c143916405b35cdd`
- [`experiment/dos8086-short-piece-stores`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-short-piece-stores) — `220aff01314d88f854b95f137f90865046b09531`
- [`experiment/dos8086-short-side-test`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-short-side-test) — `6b689b42e73b809142fbed4250238c323e5caa1c`
- [`experiment/dos8086-si-base-zero-piece-codes`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-si-base-zero-piece-codes) — `7910cb034483aeaf898c759b165716d5e2eddbdd`
- [`experiment/dos8086-si-direct-offset`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-si-direct-offset) — `39f5094458ad2f4ceab9db63181a0ec2b8ff21b4`
- [`experiment/dos8086-side-byte-only`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-side-byte-only) — `725f18fc7b8031e5d48651b797487521c4363186`
- [`experiment/dos8086-side-negation`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-side-negation) — `374d3573001fbcaaac3fb279eb4dc20ace5391ae`
- [`experiment/dos8086-signextend-dir-before-terminator`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-signextend-dir-before-terminator) — `2e2b7f9ccb2693a26306f302f6bc95dc8aa2377b`
- [`experiment/dos8086-single-output-register`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-single-output-register) — `a1e65b2eca673a56b7dddd3777475aa1d9e61ebc`
- [`experiment/dos8086-skip-unreachable-top-row`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-skip-unreachable-top-row) — `4562e5f2ad17b193ec53ca0b7fa8b155692f2c29`
- [`experiment/dos8086-source-pointer-before-load`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-source-pointer-before-load) — `ebb294e9be5e45b15bb9944d9d078704b41fa51e`
- [`experiment/dos8086-specialize-black-orientation`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-specialize-black-orientation) — `e3ecf93ec32bf61c5edfde5d673dfe67d0ee1e9b`
- [`experiment/dos8086-specialize-initial-side`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-specialize-initial-side) — `7686a854400b91c47145bbfdd5b564aeb1bf5646`
- [`experiment/dos8086-specialize-no-captures`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-specialize-no-captures) — `5a9d9d3c56d31f6de2c49ae5fc5b8c09cc73c0b0`
- [`experiment/dos8086-specialize-sentinel-check`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-specialize-sentinel-check) — `6021972b41778bda6b05f5e68c65c97103d4b343`
- [`experiment/dos8086-specials-from-di`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-specials-from-di) — `b437455c64497d3a34eee75cac9fa11c77f1e20b`
- [`experiment/dos8086-standard-data-prune`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-standard-data-prune) — `03ee1861df0d2441049469bb3c17fc5c0bd807b5`
- [`experiment/dos8086-start-fallthrough`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-start-fallthrough) — `20b0ea28e94b343806d223b8b675ac7362b386ed`
- [`experiment/dos8086-start-position-special-directions`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-start-position-special-directions) — `32758c9851fc91d8adcbe456231860a43821a166`
- [`experiment/dos8086-table-relative-base`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-table-relative-base) — `79ee7b1d641efd9bcf3d221beeab8b52ce0d6fed`
- [`experiment/dos8086-table-tail`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-table-tail) — `1df4b8ed3acac8364f9d926fa65fef69b83867ca`
- [`experiment/dos8086-ten-column-start-board`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-ten-column-start-board) — `b0d648263ce16334f72ac7106a48a252ec6c188c`
- [`experiment/dos8086-use-zero-cx-terminator`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-use-zero-cx-terminator) — `6e2ee3b9ef8fb3860214d7dd85ac2ddbf6456c55`
- [`experiment/dos8086-width10-mailbox`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-width10-mailbox) — `fe6b1e31ce5b331614ada7dfc18dcf7b26af6922`
- [`experiment/dos8086-width10-single-guard`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-width10-single-guard) — `17a677fe381335fabf990043285018323a60a801`
- [`experiment/dos8086-xchg-direction`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-xchg-direction) — `732df954defc2903c248c43cc89b1a9ba5932686`
- [`experiment/dos8086-xchg-lea-direction-base`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-xchg-lea-direction-base) — `fdf5197c000bfd752ad5fbf3a66ab7c26d5e104b`
- [`experiment/dos8086-zero-code-and-saved-si`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-zero-code-and-saved-si) — `ed87ce77beddf35c4bd508c221d4d98b17674a65`
- [`experiment/dos8086-zero-index-dispatch`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-zero-index-dispatch) — `56c616e1f80cadeb4271dd1cf26103e1d2d1c4ac`
- [`experiment/dos8086-zero-piece-code`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-zero-piece-code) — `3312a1320e890c518cf81b4f5164000af8fcfbf9`
- [`experiment/dos8086-zero-tail-terminator`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-zero-tail-terminator) — `01a41786bc68dc0ca2b09493c7038c188b203b98`
- [`experiment/dos8086-zero-terminated-moves`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos8086-zero-terminated-moves) — `de3d05cfebf6746ed99f306ec16fd5a74efbc495`
- [`experiment/dos-com-100-byte`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/dos-com-100-byte) — `c7639ff4c2bfbf9cdb289f6f046dbfe9b59ed095`
- [`experiment/elf-sectionless-minimal`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/elf-sectionless-minimal) — `f11d88fbd8bcdba61c7c2181888f43122c624f1f`
- [`experiment/freestanding-size-alignment`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/freestanding-size-alignment) — `77cee54c3695e69959d57bcd846806c978414d46`
- [`experiment/init-lsb-repmovsb`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/init-lsb-repmovsb) — `ac7582a9aca994a580d03044f9ee1ea5aabb7ec2`
- [`experiment/platform-size-survey`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/platform-size-survey) — `a53f8703509755581e0bcb07a9dee9e6332423c7`
- [`experiment/repmovsb-mailbox-copy`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/repmovsb-mailbox-copy) — `265dc84a1dbfd14c710adef365a31305ab8e9bf8`
- [`experiment/repmovsb-single-asm`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/repmovsb-single-asm) — `d1ce3bcb79b3b6cac228b2333b6740e5c82a8549`
- [`experiment/x86-startpos-asm`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/x86-startpos-asm) — `2b316f05e8968f7ee4fece3da26e88d1b523dd50`
- [`experiment/z80-354-design`](https://github.com/yh192168/MINI-PROGRAMS/tree/experiment/z80-354-design) — `f9fa9c5f78f10beeb220fe9ba2360ed9247e1d0b`
- [`feature/project-pages`](https://github.com/yh192168/MINI-PROGRAMS/tree/feature/project-pages) — `eddef78648c6e865896fd577c04eac4fa2440cfe`
- [`fix/shogi-history-site-and-links`](https://github.com/yh192168/MINI-PROGRAMS/tree/fix/shogi-history-site-and-links) — `8b6a0b29f380181b03806bf26705d99a790d2f0b`
- [`full-rules-engine`](https://github.com/yh192168/MINI-PROGRAMS/tree/full-rules-engine) — `a14f0ec051b08bd2cedca1250ad9cc3f30289353`
- [`main`](https://github.com/yh192168/MINI-PROGRAMS/tree/main) — `801d0cb9db28d6afcee0ade75213568dd7f36937`
- [`research/bit-piece-map`](https://github.com/yh192168/MINI-PROGRAMS/tree/research/bit-piece-map) — `dc253c6c96ac5f4029a5719252dd525a5b1d6fbb`
- [`research/bitwise-index-experiments`](https://github.com/yh192168/MINI-PROGRAMS/tree/research/bitwise-index-experiments) — `70a8bb9a0349b1710573c8baa76cd0e22bc62b2d`
- [`research/elf32-header-overlap`](https://github.com/yh192168/MINI-PROGRAMS/tree/research/elf32-header-overlap) — `21dc6fd5cb1ef900dfe347896492d6cc1e3de46b`
- [`research/extreme-minsize`](https://github.com/yh192168/MINI-PROGRAMS/tree/research/extreme-minsize) — `dc253c6c96ac5f4029a5719252dd525a5b1d6fbb`
- [`research/i386-size-optimization`](https://github.com/yh192168/MINI-PROGRAMS/tree/research/i386-size-optimization) — `74bd25bc45887d86610f038daf8084923f0b697e`
- [`research/snapshot-protocol-benchmarks`](https://github.com/yh192168/MINI-PROGRAMS/tree/research/snapshot-protocol-benchmarks) — `9cff1c0b154674757c8c0a38883e5aa433e33dc0`
- [`research/strict-input-fastpath`](https://github.com/yh192168/MINI-PROGRAMS/tree/research/strict-input-fastpath) — `4bf23aed8b2db8674241a115271749a979d39921`
- [`restructure/mini-program-series`](https://github.com/yh192168/MINI-PROGRAMS/tree/restructure/mini-program-series) — `3ef15d2c06176c97f96d0f0ecf01e2d9d126e81f`
- [`site/brand-refresh-192168-26a79a`](https://github.com/yh192168/MINI-PROGRAMS/tree/site/brand-refresh-192168-26a79a) — `6470b8bcf545098ce59151dfbe58895c68500032`
- [`site/project-dashboard`](https://github.com/yh192168/MINI-PROGRAMS/tree/site/project-dashboard) — `7a44194a63195d99201fd962c9dfede27628854c`
- [`verify/initialized-lsb-combination`](https://github.com/yh192168/MINI-PROGRAMS/tree/verify/initialized-lsb-combination) — `7681d97052d4dcb5ce50021ed1a11d28f4c34c6c`
- [`verify/next-size-matrix`](https://github.com/yh192168/MINI-PROGRAMS/tree/verify/next-size-matrix) — `fe34247ac5fc2bbe26e1b4b7bc17b86c6e7f506c`
- [`verify/raw-control-and-rle`](https://github.com/yh192168/MINI-PROGRAMS/tree/verify/raw-control-and-rle) — `02caba65bf1ccbab847e89d291c6a91e9a9e35a6`
- [`work/add-standalone-and-15-ideas`](https://github.com/yh192168/MINI-PROGRAMS/tree/work/add-standalone-and-15-ideas) — `ae96510a06d91b0e99a953718128322cd77ccf4d`
- [`work/fps-and-standalone-bootable`](https://github.com/yh192168/MINI-PROGRAMS/tree/work/fps-and-standalone-bootable) — `801d0cb9db28d6afcee0ade75213568dd7f36937`
- [`work/fps-minimal-game`](https://github.com/yh192168/MINI-PROGRAMS/tree/work/fps-minimal-game) — `37f52699779eb4dface550b124fb6a16187957bf`
- [`work/fps-minimal-game-v2`](https://github.com/yh192168/MINI-PROGRAMS/tree/work/fps-minimal-game-v2) — `a20dce78e7e4ee6887141d81c0e5d5d136e0108c`
- [`work/freestanding-chess-pong`](https://github.com/yh192168/MINI-PROGRAMS/tree/work/freestanding-chess-pong) — `9182c596dd4166514a1fb3a0b8e8e557c1c61788`
- [`work/initial-size-candidates`](https://github.com/yh192168/MINI-PROGRAMS/tree/work/initial-size-candidates) — `0a1895c4d0c48cdac91bb55a7108dba22be355bd`
- [`work/migrate-shogi-under-programs`](https://github.com/yh192168/MINI-PROGRAMS/tree/work/migrate-shogi-under-programs) — `a34a9d5ca57a0c1b68dc42c6c9ba7520d7105143`

## Branch families and their purpose

- `experiment/dos8086-*`: instruction encoding, register reuse, board initialization, mailbox/sentinel layout, direction tables, scanning, move-list output, and move-generation optimizations.
- `experiment/dos-com-100-byte`: 100-byte target and DOS COM/Z80 challenger work.
- `experiment/z80-354-design`: Z80 architecture and compact-code design exploration.
- `experiment/platform-size-survey`, `experiment/elf-sectionless-minimal`, and `experiment/freestanding-size-alignment`: executable format, loader overhead, and target-platform comparisons.
- `experiment/x86-startpos-asm`, `experiment/init-lsb-repmovsb`, and `experiment/repmovsb-*`: alternate initialization and memory-copy strategies.
- `research/*`: bit-level representations, i386 size optimization, ELF header overlap, snapshot protocols, and strict-input fast paths.
- `verify/*`: independent size matrices, initialized-board combinations, and compression experiments.
- `full-rules-engine`: separate development line for the rules-complete Shogi implementation.
- `work/*` and `site/*`: series migration, site publication, and project-level work.

## History policy

1. The complete chronological record remains in [`development-log.md`](development-log.md). Do not replace it with a summary.
2. Current reference code and tests live under [`../src/`](../src/), [`../tests/`](../tests/), [`../dos8086/`](../dos8086/), and [`../bench/`](../bench/).
3. Keep rejected and larger experiments. Their results prevent repeating failed optimizations and form part of the evidence trail.
4. When adopting an experiment, port only the verified change into `main`, run the shared tests, record the exact size delta, and link the source branch and commit.
5. Keep the measured executable separate from its test harness. Record binary hash, assembler/compiler version, build flags, loader assumptions, runtime RAM, and behavior contract.
6. A branch or source snapshot is not itself proof of a Guinness record. Only a candidate that satisfies an approved title definition and its evidence requirements can be submitted.

