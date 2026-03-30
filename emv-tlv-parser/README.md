# EMV TLV Parser

Simple EMV TLV parser written in C++.

This project parses hexadecimal EMV TLV payloads and extracts:

- Tag
- Length
- Value
- Known EMV tag description

It also validates malformed inputs and includes basic unit tests.

## Features

- Parse EMV hexadecimal buffers
- Support single-byte and multi-byte tags
- Decode TLV length fields
- Extract raw values
- Resolve known EMV tag descriptions
- Detect invalid hex input
- Detect odd-length payloads
- Detect invalid TLV length overflow
- Include basic unit tests

## Project Structure

```text
emv-tlv-parser/
├── CMakeLists.txt
├── include/
│   ├── emv_tags.hpp
│   ├── tlv_parser.hpp
│   └── tlv_types.hpp
├── src/
│   ├── emv_tags.cpp
│   ├── main.cpp
│   └── tlv_parser.cpp
└── tests/
    └── parser_tests.cpp
```

## Requirements

- CMake 3.10+
- C++17 compatible compiler
- macOS, Linux, or Windows

## Build

```bash
cmake -S . -B build
cmake --build build
```

## Usage

Run the parser with a hexadecimal EMV TLV payload:

```bash
./build/emv_tlv_parser 9F02060000000010005F2A02098682025800
```

### Example Input

```text
9F02060000000010005F2A02098682025800
```

### Expected Output

```text
Tag: 9F02 | Len: 6 | Value: 000000001000 | Desc: Amount, Authorised
Tag: 5F2A | Len: 2 | Value: 0986 | Desc: Transaction Currency Code
Tag: 82 | Len: 2 | Value: 5800 | Desc: Application Interchange Profile
```

## Error Handling Examples

### Invalid Hex Character

```bash
./build/emv_tlv_parser 9F02GG
```

### Odd-Length Payload

```bash
./build/emv_tlv_parser 9F020
```

### Invalid TLV Length Overflow

```bash
./build/emv_tlv_parser 9F02060000
```

## Tests

Run the test executable:

```bash
./build/parser_tests
```

Expected output:

```text
[OK] All parser tests passed.
```

### Current Test Coverage

- Valid TLV parsing
- Multi-byte tag parsing
- Known tag description lookup
- Invalid hex character rejection
- Odd-length input rejection
- TLV length overflow rejection
- Unknown tag handling

## Supported Tags

Current known EMV tags:

| Tag | Description |
| --- | --- |
| 82 | Application Interchange Profile |
| 84 | Dedicated File (DF) Name |
| 95 | Terminal Verification Results |
| 9A | Transaction Date |
| 9C | Transaction Type |
| 5F2A | Transaction Currency Code |
| 9F02 | Amount, Authorised |
| 9F10 | Issuer Application Data |
| 9F26 | Application Cryptogram |
| 9F36 | Application Transaction Counter |
| 9F37 | Unpredictable Number |
| 70 | EMV Record Template |
| 77 | Response Message Template Format 2 |
| 6F | FCI Template |
| A5 | FCI Proprietary Template |

## Technical Details

### Tag Parsing

Supports:

- Single-byte tags
- Multi-byte tags

Examples:

- `82`
- `9F02`
- `5F2A`

### Length Parsing

Supports:

- Short form length
- Long form length

Examples:

- `06`
- `81 80`
- `82 01 F4`

### Constructed Tag Detection

The parser already detects constructed tags using the EMV BER-TLV rule:

- First tag byte with bit `0x20` set

Examples of constructed tags:

- `70`
- `77`
- `6F`
- `A5`

Nested parsing support can be added in a future version.

## Future Improvements

- Full BER-TLV support
- Nested TLV parsing
- JSON export
- Recursive constructed tag support
- APDU response parsing
- Larger EMV tag database
- Google Test integration
- CTest integration
- CLI options
- File input support

## Example Resume Description

- Developed a C++ EMV TLV parser for hexadecimal buffers
- Implemented BER-TLV tag and length decoding
- Added support for multi-byte EMV tags
- Added validation for malformed TLV payloads
- Built automated parser tests for valid and invalid scenarios
