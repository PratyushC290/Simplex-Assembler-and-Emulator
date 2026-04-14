# SIMPLEX Assembler & Emulator

**Author:** Pratyush Chandra   
**Course:** CS2206 Mini-Project  

## Overview
This project implements a complete toolchain (Assembler and Emulator) for the custom 32-bit SIMPLEX architecture. Written in strict, robust C89, the assembler translates human-readable SIMPLEX assembly language into machine-executable binary code, while the emulator simulates a CPU environment to execute those generated binaries.

## ISA
<img width="846" height="1325" alt="macshot-clipboard-4A1A142F-BEB4-49E5-B6E3-E6DB92DFF8D7" src="https://github.com/user-attachments/assets/2e84bdb5-bff3-4d83-8e5c-72d028c93fb1" />


## Key Features
* **Two-Pass Architecture:** Safely resolves forward references and computes exact PC-relative offsets for branching instructions without artificial constraints.
* **Robust Lexical Parsing:** Utilizes strict, stateful tokenization (`strtok`) to flawlessly handle unpredictable whitespace, tabs, inline comments, and varying line-endings (e.g., Windows `\r\n` vs Linux `\n`).
* **Advanced Error Handling:** Defensive programming catches and logs assembly errors without crashing, including:
  * Duplicate or Bogus Label declarations
  * Missing, trailing, or invalid operands
  * 24-bit operand capacity overflows
  * Undefined labels and unknown mnemonics
* **Safe Base-Agnostic Math:** Uses `strtol` to natively accept decimal, hexadecimal (`0x`), and octal (`0`) operand values.
* **Strict C89 Compliance:** Built without modern C extensions for maximum portability and system-level accuracy.

## Architecture Specifications
The SIMPLEX architecture expects a 32-bit instruction word, formatted precisely as follows:
* **Opcode (Least Significant 8 bits):** Defines the instruction mnemonic.
* **Operand (Most Significant 24 bits):** Stores values or memory offsets.

### Endianness & Memory
The assembler uses host-dependent native byte ordering (Little-Endian on most modern systems) to write raw electrical 1s and 0s to the `.obj` file. The emulator correctly implements **Sign Extension** on 24-bit Two's Complement negative operands to ensure flawless arithmetic translation when decoding back into 32-bit C integers.

## File Formats Generated
When executed, the assembler automatically generates three artifacts for any given `program.asm` file:
1. `program.obj`: The raw, machine-readable binary memory dump.
2. `program.lst`: A beautifully aligned, human-readable listing file displaying the Program Counter (PC), 32-bit Machine Code, and the original assembly source text.
3. `program.log`: A detailed logging file containing warning/error messages and line numbers for rapid debugging.

## Compilation & Usage

### 1. Compiling the Tools
Since the code strictly adheres to ANSI C standards, it can be compiled using standard `gcc` flags:
```bash
gcc -std=c89 -pedantic -o assembler assembler.c
gcc -std=c89 -pedantic -o emulator emulator.c
