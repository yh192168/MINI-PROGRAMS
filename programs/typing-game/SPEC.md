# Typing Game v0.1

- Input is one target UTF-8/ASCII byte string and one typed byte string; v0.1 scoring treats bytes as characters, so non-ASCII display and grapheme segmentation are out of scope.
- Position-by-position matching determines correct characters.
- Accuracy = correct positions ÷ max(target length, typed length), as integer percent.
- Net WPM = correct characters ÷ 5 per minute; reported as integer milli-WPM.
- Elapsed time must be nonzero.
- This core measures scoring only; the terminal timer/UI is a separate layer.
