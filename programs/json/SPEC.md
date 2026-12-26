# JSON Validator v0.1

- Implements JSON values: object, array, string, number, true, false, null.
- Validates commas, colons, quoting, escapes, number grammar, and trailing input.
- Maximum recursive nesting depth: 32.
- Does not allocate a DOM, preserve source locations, or provide JSONPath.
- Character encoding is byte-level; escaped Unicode syntax is validated, while raw UTF-8 validity is not separately checked.
