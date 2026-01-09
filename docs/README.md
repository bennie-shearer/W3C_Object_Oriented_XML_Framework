# W3C Object Oriented XML Framework
Version 4.2.8

[![C++20](https://img.shields.io/badge/C%2B%2B-20-blue.svg)](https://isocpp.org/std/status)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](LICENSE.txt)
[![Tests](https://img.shields.io/badge/Tests-119%20Passed-brightgreen.svg)](tests/)

## Overview

A production-grade, header-only C++20 XML library designed for mainframe emulation environments. Zero external dependencies, cross-platform compatibility (Windows, Linux, macOS).

## Features

### Core XML Support
- Full XML 1.0 parsing and serialization
- CDATA sections, comments, processing instructions
- Entity encoding/decoding (predefined + numeric)
- Namespace support
- Pretty printing with configurable options

### Query & Navigation
- XPath-like query engine with predicates
- XPath axis support (parent, ancestor, sibling, descendant)
- Recursive element search
- Attribute filtering
- Element path tracking

### Transformations
- XSLT-like transformation rules
- XML Canonicalization (C14N)
- Document merging and diffing
- Bidirectional JSON conversion
- Document normalization

### v4.2.8 Enhancements

| Feature | Description |
|---------|-------------|
| **Sibling Navigation** | getNextSibling(), getPreviousSibling(), getSiblingIndex() |
| **Position Checks** | isFirstChild(), isLastChild() |
| **Child Creation** | createChild(tag), createChild(tag, text), createChild(tag, attrs) |
| **Text Utilities** | hasTextContent(), hasText(), getTrimmedText(), getTextNodes() |
| **Attribute Utilities** | getAttributeList(), setAttributeList(), copyAttributesFrom() |
| **Structural Comparison** | structurallyEquals() method |
| **Unicode Fixes** | All Unicode replaced with ASCII-safe alternatives |
| **Test Suite** | 119 comprehensive tests across 13 categories |

### v4.2.6 Enhancements

| Feature | Description |
|---------|-------------|
| **getPath()** | Get XPath-style path to element |
| **getChildText()** | Get text content of named child element |
| **hasChildElements()** | Check for child elements (not text nodes) |
| **countChildrenByTag()** | Count children with specific tag |
| **removeAllChildrenByTag()** | Batch remove children by tag |
| **swapChildren()** | Swap child positions |
| **sortChildrenByTag()** | Sort children alphabetically |
| **Attribute Type Conversion** | asInt, asDouble, asBool methods |
| **XmlDocument Enhancements** | isEmpty(), clear(), getElementCount() |

### v4.0.0 Features

| Feature | Description |
|---------|-------------|
| **Base64 Encoding** | Encode/decode binary data |
| **XOR Cipher** | Simple encryption for obfuscation |
| **Document Hashing** | DJB2 hash algorithm |
| **Document Signing** | Hash-based signatures with timestamps |
| **Element Path Tracking** | Full XPath-style paths |
| **Lazy Parsing** | Deferred parsing for large documents |
| **XML Catalog** | URI resolution for external resources |
| **Batch Processing** | Process multiple documents efficiently |
| **Validation Callbacks** | Custom validation rules |
| **Document Events** | Observer pattern for modifications |
| **Undo/Redo Support** | Command pattern with history |
| **Async Parsing** | Non-blocking with progress callbacks |
| **Document Cloning** | Deep copy support |
| **XML Templates** | Variable substitution engine |
| **XML Comparison** | Structural diff utilities |

## Quick Start

### Build with CMake

```bash
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build .
```

### Build with Make

```bash
make all
make test
```

### Build with MinGW (Windows)

```batch
mkdir build && cd build
cmake .. -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build .
```

### Run Tests

```bash
./test_xml_framework
```

### Run Benchmarks

```bash
./benchmark_xml_framework
```

## Usage Examples

### Basic Parsing

```cpp
#include "xml_framework.hpp"
using namespace xml;

auto result = XmlDocument::parse("<root><item>Hello</item></root>");
if (result) {
    std::cout << result->root()->tag() << std::endl;
}
```

### XPath Queries

```cpp
auto doc = XmlDocument::parse(xmlString);
auto items = doc->query("//item[@id='1']");
for (const auto& item : items) {
    std::cout << item->getText() << "\n";
}
```

### Builder Pattern

```cpp
XmlBuilder builder("root");
auto doc = builder
    .attr("version", "1.0")
    .begin("item")
        .attr("id", "1")
        .text("Content")
    .end()
    .buildDocument();
```

### Base64 Encoding (v4.0.0+)

```cpp
std::string encoded = encoding::Base64::encode("Hello, World!");
std::string decoded = encoding::Base64::decode(encoded);
```

### Document Hashing (v4.0.0+)

```cpp
std::string hash = crypto::SimpleHash::hashHex(doc.serialize());
```

### Document Signing (v4.0.0+)

```cpp
auto signature = DocumentSigner::sign(doc);
bool valid = DocumentSigner::verify(doc, signature);
```

### Streaming Parser

```cpp
streaming::XmlStreamReader reader(xmlString);
reader.onStartElement([](const std::string& tag, const auto& attrs) {
    std::cout << "Element: " << tag << "\n";
});
reader.parse();
```

### Custom Validation (v4.0.0+)

```cpp
ValidationCallbacks validator;
validator.addElementValidator("item", [](const auto& elem, std::string& error) {
    if (!elem->hasAttribute("id")) {
        error = "Missing 'id' attribute";
        return false;
    }
    return true;
});
auto errors = validator.validate(doc);
```

### Document Comparison (v4.0.0+)

```cpp
auto result = XmlComparator::compare(doc1, doc2);
if (!result.equal) {
    std::cout << result.summary() << "\n";
}
```

## Project Structure

```
xml_framework_v4_2_7/
|-- include/
|   +-- xml_framework.hpp    # Header-only library (~235KB)
|-- src/
|   +-- xml_framework.cpp    # Optional compiled implementation
|-- examples/
|   |-- example_basic.cpp
|   +-- example_v400_features.cpp
|-- tests/
|   +-- test_xml_framework.cpp   # 119 comprehensive tests
|-- benchmarks/
|   +-- benchmark_xml_framework.cpp
|-- docs/
|   |-- README.md            # This file
|   |-- CHANGELOG.md         # Version history
|   |-- API_REFERENCE.md     # API documentation
|   |-- PERFORMANCE_GUIDE.md # Benchmarking guide
|   |-- LICENSE.txt          # MIT License
|   |-- AUTHORS.txt          # Author information
|   +-- ... (additional guides)
|-- cmake/
|-- scripts/
|-- CMakeLists.txt
+-- Makefile
```

## Build Options

| Option | Default | Description |
|--------|---------|-------------|
| `XML_BUILD_TESTS` | ON | Build test suite |
| `XML_BUILD_EXAMPLES` | ON | Build example programs |
| `XML_BUILD_BENCHMARKS` | ON | Build benchmarks |
| `XML_ENABLE_WARNINGS` | ON | Enable compiler warnings |
| `XML_ENABLE_SANITIZERS` | OFF | Enable address/undefined sanitizers |

## Requirements

- C++20 compliant compiler
  - GCC 10+ 
  - Clang 12+
  - MSVC 2019 16.10+
  - MinGW-w64 with GCC 10+
- CMake 3.20+ (for CMake builds)

## Test Coverage

The v4.2.8 test suite includes 110+ tests across 12 categories:

| Category | Tests | Coverage |
|----------|-------|----------|
| Parsing | 15 | Elements, attributes, CDATA, entities |
| XPath | 12 | Paths, predicates, axes, functions |
| Serialization | 10 | Pretty print, minify, roundtrip |
| Builder | 8 | Fluent API, nesting, shortcuts |
| Streaming | 8 | SAX-style events, writer |
| Validation | 7 | Callbacks, schema types |
| Crypto | 10 | Base64, XOR, hash, signing |
| Events | 5 | Observer pattern, dispatch |
| Comparison | 5 | Structural diff |
| Templates | 5 | Variable substitution |
| Misc | 10 | Version, config, utilities |
| v4.2.8 Features | 15 | New element and document methods |

## Performance

See [PERFORMANCE_GUIDE.md](PERFORMANCE_GUIDE.md) for detailed benchmarks.

Typical performance on modern hardware:
- Parse 1000 elements: ~2-5 ms
- Serialize 1000 elements: ~1-3 ms
- XPath query (1000 elements): ~0.5-2 ms
- Base64 encode 10KB: ~0.1 ms

## Documentation

All documentation is available in the `docs/` directory:

- **CHANGELOG.md** - Version history and release notes
- **API_REFERENCE.md** - Complete API documentation
- **QUICKSTART.md** - Getting started guide
- **PERFORMANCE_GUIDE.md** - Benchmarking methodology
- **XPATH_GUIDE.md** - XPath query syntax
- **STREAMING_GUIDE.md** - SAX-style streaming parser
- **VALIDATION_GUIDE.md** - Schema validation
- **SECURITY_GUIDE.md** - XXE protection, sanitization
- **BACKGROUND.md** - History and design philosophy

## License

This project is licensed under the MIT License - see the [LICENSE.txt](LICENSE.txt) file for details.

---

Copyright (c) 2025-2026 Bennie Shearer

---

## Acknowledgments

Special thanks to:

| Organization | Website |
|--------------|---------|
| XML by W3C | https://www.w3.org/ |
| CLion by JetBrains s.r.o. | https://www.jetbrains.com/clion/ |
| Claude by Anthropic PBC | https://www.anthropic.com/ |

---

*XML Framework is part of a broader mainframe emulation ecosystem including VSAM, CICS, IMS, DFSMShsm, and z/OS catalog emulators.*
