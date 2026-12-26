# Music Player v0.1

- Platform: 16-bit DOS COM on IBM PC-compatible x86.
- Output: PC speaker driven by PIT channel 2.
- Each score event is a pair: PIT divisor (0 terminates), duration in milliseconds.
- PIT base frequency: approximately 1,193,180 Hz.
- The BIOS wait service INT 15h/AH=86h provides note duration.
- This is a monophonic square-wave sequencer. It does not support PCM, MIDI files, polyphony, or arbitrary audio hardware.
- Verification should inspect PIT port writes and wait durations in an emulator, with a separate disclosure that emulator port modeling is not acoustic hardware validation.
