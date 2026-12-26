# CRC-32 v0.1

- Polynomial: reflected 0xEDB88320 (normal 0x04C11DB7).
- Initial state: 0xFFFFFFFF.
- Final XOR: 0xFFFFFFFF.
- Check vector: ASCII "123456789" => 0xCBF43926.
- This is an error-detection checksum, not a cryptographic hash.
