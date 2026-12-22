# Frame Format

| Field | Size (bytes) | Description |
| :--- | :---: | :--- |
| `SOF` | 1 | Start of frame (`0xAA`) |
| `CMD` | 1 | Command identifier |
| `LEN` | 1 | Payload length (`0..32`) |
| `PAYLOAD` | `LEN` | Raw data bytes |
| `CRC16` | 2 | Big-endian CRC-16-CCITT over `CMD`, `LEN`, and `PAYLOAD` |
