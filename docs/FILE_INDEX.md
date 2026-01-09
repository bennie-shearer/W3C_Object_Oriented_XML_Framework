# W3C Object Oriented XML Framework - File Index
Version 4.2.8

## Project Structure Overview

```
xml_framework_v3/
|-- include/
|   +-- xml_framework.hpp      # Main header file (124KB) - Include this
|-- src/
|   +-- xml_framework.cpp      # Implementation file (23KB)
|-- examples/
|   |-- examples.cpp           # Core functionality examples
|   |-- streaming_example.cpp  # SAX-style streaming examples
|   |-- transform_example.cpp  # XSLT-like transformation examples
|   +-- validation_example.cpp # XML Schema validation examples
|-- tests/
|   +-- test_xml_v3.cpp        # Comprehensive test suite (50+ tests)
|-- docs/
|   |-- README.md              # Main documentation
|   |-- QUICKSTART.md          # Getting started guide
|   |-- API_REFERENCE.md       # Complete API documentation
|   |-- CHANGELOG.md           # Version history
|   |-- SECURITY_GUIDE.md      # Security best practices
|   |-- XPATH_GUIDE.md         # XPath query guide
|   |-- STREAMING_GUIDE.md     # SAX streaming guide
|   |-- VALIDATION_GUIDE.md    # Schema validation guide
|   |-- MIGRATION_GUIDE.md     # v2.0 to v3.0 migration
|   |-- FILE_INDEX.md          # This file
|   |-- LICENSE.txt            # MIT License
|   +-- AUTHORS.txt            # Contributors
|-- cmake/
|   +-- XMLFrameworkConfig.cmake.in  # CMake package config
+-- CMakeLists.txt             # Build configuration
```

## File Descriptions

### Core Files

| File | Size | Description |
|------|------|-------------|
| `include/xml_framework.hpp` | ~124KB | Complete header-only capable library with 15+ major features |
| `src/xml_framework.cpp` | ~23KB | Implementation of non-inline functions and utilities |
| `CMakeLists.txt` | ~11KB | CMake build system with all targets and options |

### Example Files

| File | Size | Description |
|------|------|-------------|
| `examples/examples.cpp` | ~27KB | Core features: parsing, XPath, JSON, namespaces |
| `examples/streaming_example.cpp` | ~17KB | SAX-style streaming for large documents |
| `examples/transform_example.cpp` | ~20KB | XSLT-like transformations and templates |
| `examples/validation_example.cpp` | ~21KB | Schema validation and data type checking |

### Test Files

| File | Size | Description |
|------|------|-------------|
| `tests/test_xml_v3.cpp` | ~46KB | 50+ tests covering all functionality |

### Documentation Files

| File | Size | Description |
|------|------|-------------|
| `docs/README.md` | ~8.5KB | Project overview, features, build instructions |
| `docs/QUICKSTART.md` | ~9.5KB | 5-minute getting started guide |
| `docs/API_REFERENCE.md` | ~24KB | Complete class and function reference |
| `docs/CHANGELOG.md` | ~6KB | Version history and release notes |
| `docs/SECURITY_GUIDE.md` | ~9KB | Security features and best practices |
| `docs/XPATH_GUIDE.md` | ~9KB | XPath query syntax and examples |
| `docs/STREAMING_GUIDE.md` | ~12KB | SAX streaming parser usage |
| `docs/VALIDATION_GUIDE.md` | ~12KB | Schema validation tutorial |
| `docs/MIGRATION_GUIDE.md` | ~8KB | v2.0 to v3.0 upgrade guide |
| `docs/FILE_INDEX.md` | ~4KB | This file index |
| `docs/LICENSE.txt` | ~2KB | MIT License with acknowledgments |
| `docs/AUTHORS.txt` | ~1KB | Project contributors |

### Build Configuration

| File | Description |
|------|-------------|
| `CMakeLists.txt` | Main CMake configuration |
| `cmake/XMLFrameworkConfig.cmake.in` | Package configuration template |

## Feature Matrix by File

### xml_framework.hpp - Major Components

| Component | Line Range | Description |
|-----------|------------|-------------|
| `XmlNode` | ~100-200 | Base node class with visitor pattern |
| `XmlElement` | ~200-500 | Element with attributes and namespace |
| `XmlText` | ~500-600 | Text node implementation |
| `XmlCData` | ~600-700 | CDATA section handling |
| `XmlComment` | ~700-800 | Comment node |
| `XmlProcessingInstruction` | ~800-900 | PI node |
| `XmlDocument` | ~900-1200 | Document container with XPath |
| `XmlParser` | ~1200-1800 | Full DOM parser |
| `XmlStreamReader` | ~1800-2200 | SAX-style streaming |
| `XmlSchema` | ~2200-2600 | Schema definition and validation |
| `XmlTransformer` | ~2600-3000 | XSLT-like transformations |
| `XmlDiff` / `XmlMerger` | ~3000-3200 | Document comparison and merge |
| `XmlToJson` / `JsonToXml` | ~3200-3400 | JSON interoperability |
| `XmlCanonicalizer` | ~3400-3600 | C14N canonicalization |
| `ThreadSafeXmlDocument` | ~3600-3800 | Thread-safe wrapper |
| `XmlSanitizer` | ~3800-4000 | Security utilities |
| `XmlBenchmark` | ~4000-4200 | Performance measurement |

## Quick Reference

### Minimum Required Files
For basic usage, you only need:
- `include/xml_framework.hpp`
- `src/xml_framework.cpp`

### Header-Only Mode
To use as header-only, define before including:
```cpp
#define XML_FRAMEWORK_HEADER_ONLY
#include "xml_framework.hpp"
```

### Building Everything
```bash
cmake -DCMAKE_BUILD_TYPE=Release -B build
cmake --build build
```

### Running Tests
```bash
./build/bin/xml_tests      # Linux/macOS
build\bin\xml_tests.exe    # Windows
```

## Version Information

| Item | Value |
|------|-------|
| Version | 4.0.0 Enterprise Edition |
| Release Date | 2025-12-25 |
| C++ Standard | C++20 |
| Dependencies | None (STL only) |
| License | MIT |
| Author | Bennie Shearer (retired) |

## Copyright

Copyright (c) 2025 Bennie Shearer

See LICENSE.txt for full license text.
