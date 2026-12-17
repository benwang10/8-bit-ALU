# 8-bit Arithmetic Logic Unit (ALU)

An 8-bit ALU simulator implemented from scratch in C++ to explore the fundamental building blocks of processor architecture and digital logic design.

Rather than relying on built-in arithmetic operators for addition and subtraction, the ALU models binary arithmetic using logic gates, half adders, full adders, and an 8-bit ripple-carry architecture.

## Features

- Bit-level manipulation using masks and shifts
- Half and full adders implemented using Boolean logic
- 8-bit ripple-carry adder
- Two's complement subtraction using shared addition logic
- Eight ALU operations controlled by a 3-bit opcode
- Four processor status flags
- Exhaustive functional verification with 727,052 passing checks

## Supported Operations

| Opcode | Instruction | Description |
|---|---|---|
| 000 | ADD | Binary addition |
| 001 | SUB | Binary subtraction |
| 010 | AND | Bitwise AND |
| 011 | OR | Bitwise OR |
| 100 | XOR | Bitwise XOR |
| 101 | NOT | Bitwise inversion of A |
| 110 | SHL | Logical left shift |
| 111 | SHR | Logical right shift |

## Status Flags

| Flag | Description |
|---|---|
| Z — Zero | Result is zero |
| C — Carry | Unsigned carry, no-borrow indication, or discarded shift bit |
| N — Negative | Most significant result bit is set |
| V — Overflow | Signed arithmetic exceeds the representable range |

The ALU maintains an 8-bit result, supporting unsigned interpretations from 0 to 255 and signed two's complement interpretations from -128 to 127.

## Architecture

The design follows a modular, bottom-up approach:

1. Bit manipulation
2. Half adder
3. Full adder
4. 8-bit ripple-carry adder
5. Two's complement subtractor
6. Opcode selection and status flag generation

Addition and subtraction share the same arithmetic architecture, with carry propagation occurring from the least significant bit to the most significant bit.

## Verification

The implementation was validated using 727,052 automated checks, including:

- All possible 8-bit operand combinations across all eight operations
- All full-adder input combinations
- Carry propagation and unsigned arithmetic boundary cases
- Signed overflow detection
- Two's complement subtraction
- Bit manipulation and shift operations

All tests passed.

## Development

- Language: C++
- Environment: Microsoft Visual Studio
- Dependencies: C++ Standard Library

## Future Development

- Translate the C++ reference model into Verilog RTL.
- Develop hardware simulation testbenches.
- Analyze signal waveforms and propagation delay.
- Integrate the ALU into a custom 8-bit processor.
- Synthesize and deploy the processor onto an FPGA.

## Author

Ben Wang — Computer Engineering, University of California, Los Angeles
