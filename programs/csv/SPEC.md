# CSV Parser v0.1

- Parses one CSV record (one line) into NUL-separated fields in a caller buffer.
- Unquoted commas separate fields.
- Quoted fields may include commas.
- A doubled quote inside a quoted field represents one literal quote.
- A closing quote must be followed by comma or end of input.
- Newlines inside quotes, embedded NUL bytes, and multi-record files are out of scope.
- The caller receives the field count and the total bytes written.
