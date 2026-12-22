# uart-protocol-parser

Zero-allocation C11 binary frame parser and deterministic ring buffer designed for resource-constrained embedded systems (STM32 / Cortex-M).

## Features
- **Deterministic Ring Buffer (FIFO)**: Lock-free single-producer / single-consumer design, no `malloc`.
- **Binary Frame Parser**: State-machine-based decoding (`SOF` -> `CMD` -> `LEN` -> `PAYLOAD` -> `CRC16`).
- **CRC-16-CCITT Validation**: Detects transmission errors and recovers cleanly from corrupted streams.
- **Host-Side Unit Tests**: Built and verified with CMake & GCC on Linux/WSL2.

## Build & Run Tests (Linux / WSL2)
```bash
cmake -S . -B build
cmake --build build
./build/test_parser
