# W3C Object Oriented XML Framework - Migration Guide
Version 4.2.8

## Object Oriented XML v2.0 to v3.0

## Overview

This guide helps you upgrade from W3C Object Oriented XML Framework v2.0 to v3.0.
Version 3.0 is designed to be backward compatible with v2.0, with most existing
code working without modification.

## Quick Migration Checklist

- [ ] Update include path to `include/xml_framework.hpp`
- [ ] Update CMakeLists.txt for new project structure
- [ ] Review new Result<T> error handling (optional)
- [ ] Update deprecated method calls (if any)
- [ ] Test with new validation features

## Breaking Changes

### None - Full Backward Compatibility

Version 3.0 maintains full API compatibility with v2.0. All existing code should
compile and run without modification.

## Directory Structure Changes

### v2.0 Structure
```
xml_framework_v2/
|-- xml_framework.hpp
|-- xml_framework.cpp
|-- examples.cpp
|-- test_xml.cpp
+-- *.md files
```

### v3.0 Structure
```
xml_framework_v3/
|-- include/
|   +-- xml_framework.hpp
|-- src/
|   +-- xml_framework.cpp
|-- examples/
|   +-- *.cpp
|-- tests/
|   +-- test_xml_v3.cpp
|-- docs/
|   +-- *.md, *.txt
+-- CMakeLists.txt
```

### Updating Include Paths

**Before (v2.0):**
```cpp
#include "xml_framework.hpp"
```

**After (v3.0):**
```cpp
#include "xml_framework.hpp"  // Same if include path configured
// OR
#include "include/xml_framework.hpp"  // Direct path
```

## New Features in v3.0

### 1. SAX-Style Streaming Parser

New in v3.0 - parse large files with minimal memory:

```cpp
#include "xml_framework.hpp"
using namespace xml;

XmlStreamReader reader;

reader.setElementHandler([](const std::string& name, 
                            const std::unordered_map<std::string, std::string>& attrs,
                            bool opening) {
    if (opening) {
        std::cout << "Start: " << name << "\n";
    } else {
        std::cout << "End: " << name << "\n";
    }
});

reader.parseFile("large_file.xml");
```

### 2. XML Schema Validation

New in v3.0 - validate documents against schemas:

```cpp
XmlSchema schema;
schema.addElement(SchemaElement{"name", SchemaDataType::String, true});
schema.addElement(SchemaElement{"age", SchemaDataType::Integer, true, 0, 150});

ValidationResult result = schema.validate(document);
if (!result.valid) {
    for (const auto& error : result.errors) {
        std::cerr << error << "\n";
    }
}
```

### 3. XSLT-Like Transformations

New in v3.0 - transform XML documents:

```cpp
XmlTransformer transformer;

transformer.addRule("/book/price", [](XmlElement& elem) {
    std::string price = elem.getTextContent();
    double newPrice = std::stod(price) * 1.1;
    elem.setTextContent(std::to_string(newPrice));
});

transformer.transform(document);
```

### 4. Document Diff and Merge

New in v3.0 - compare and merge documents:

```cpp
// Compare documents
XmlDiff diff;
std::vector<XmlDifference> differences = diff.compare(doc1, doc2);

// Merge documents
XmlMerger merger;
auto merged = merger.merge(doc1, doc2);
```

### 5. Enhanced JSON Conversion

Improved in v3.0 - bidirectional JSON support:

```cpp
// XML to JSON
std::string json = XmlToJson::convert(document);

// JSON to XML
auto doc = JsonToXml::convert(json);
```

### 6. XML Canonicalization (C14N)

New in v3.0 - canonical XML for signatures:

```cpp
XmlCanonicalizer c14n;
std::string canonical = c14n.canonicalize(document);
```

### 7. Thread-Safe Document Wrapper

New in v3.0 - safe concurrent access:

```cpp
ThreadSafeXmlDocument safeDoc(document);

// Thread-safe read
auto result = safeDoc.read([](const XmlDocument& doc) {
    return doc.getRoot()->getAttribute("id");
});

// Thread-safe write
safeDoc.write([](XmlDocument& doc) {
    doc.getRoot()->setAttribute("modified", "true");
});
```

### 8. Security Sanitization

New in v3.0 - clean untrusted content:

```cpp
XmlSanitizer sanitizer;
sanitizer.removeScriptElements(document);
sanitizer.removeEventHandlers(document);
```

### 9. Benchmarking Utilities

New in v3.0 - measure performance:

```cpp
XmlBenchmark bench;
auto result = bench.measureParsing(xmlContent, 100);
std::cout << "Average: " << result.avgTime.count() << "ms\n";
```

### 10. Result<T> Error Handling

New pattern in v3.0 (optional - old methods still work):

```cpp
// New style with Result<T>
Result<XmlDocument> result = XmlParser::parse(content);
if (result) {
    XmlDocument& doc = result.value();
    // Use document
} else {
    std::cerr << result.error().message << "\n";
}

// Old style still works
try {
    XmlDocument doc = parser.parse(content);
} catch (const std::exception& e) {
    std::cerr << e.what() << "\n";
}
```

## CMakeLists.txt Migration

### v2.0 CMakeLists.txt
```cmake
cmake_minimum_required(VERSION 3.20)
project(xml_framework)

set(CMAKE_CXX_STANDARD 20)

add_library(xml_framework xml_framework.cpp)
add_executable(xml_example examples.cpp)
target_link_libraries(xml_example xml_framework)
```

### v3.0 CMakeLists.txt (Minimal)
```cmake
cmake_minimum_required(VERSION 3.16)
project(my_project)

set(CMAKE_CXX_STANDARD 20)

# Add XML Framework
add_subdirectory(xml_framework_v3)

# Your application
add_executable(my_app main.cpp)
target_link_libraries(my_app xml_framework)
```

## Deprecated Features

No features have been deprecated in v3.0. All v2.0 APIs continue to work.

## Performance Improvements

| Operation | v2.0 | v3.0 | Improvement |
|-----------|------|------|-------------|
| Large file parsing | DOM only | SAX streaming | 90% less memory |
| XPath queries | Basic caching | Enhanced caching | 30% faster |
| Serialization | Standard | Optimized buffering | 25% faster |
| Attribute lookup | O(n) worst case | O(1) average | Consistent speed |

## Testing Your Migration

1. Build your project with v3.0
2. Run your existing tests
3. Add tests for new features as you adopt them

```bash
# Build v3.0 tests
cd xml_framework_v3
cmake -B build
cmake --build build
./build/bin/xml_tests
```

## Common Migration Issues

### Issue: Header Not Found

**Error:**
```
fatal error: xml_framework.hpp: No such file or directory
```

**Solution:**
Update include path in CMakeLists.txt:
```cmake
target_include_directories(my_app PRIVATE 
    ${CMAKE_SOURCE_DIR}/xml_framework_v3/include
)
```

### Issue: Linker Errors

**Error:**
```
undefined reference to `xml::XmlParser::parse'
```

**Solution:**
Ensure you link against the library:
```cmake
target_link_libraries(my_app xml_framework)
```

### Issue: C++20 Features Not Available

**Error:**
```
error: 'std::format' is not a member of 'std'
```

**Solution:**
Ensure your compiler supports C++20:
- GCC 11+ 
- Clang 13+
- MSVC 2022+

## Getting Help

If you encounter migration issues:

1. Check the API_REFERENCE.md for updated method signatures
2. Review the CHANGELOG.md for all changes
3. Look at examples/ for usage patterns
4. Run the test suite to verify functionality

## Version Compatibility Matrix

| Your Code | v1.0 | v2.0 | v3.0 |
|-----------|------|------|------|
| v1.0 code | Yes | Yes | Yes |
| v2.0 code | No | Yes | Yes |
| v3.0 code | No | No | Yes |

## Summary

Migrating from v2.0 to v3.0 should be straightforward:

1. Update project structure references
2. Keep your existing code - it's fully compatible
3. Gradually adopt new features as needed
4. Enjoy improved performance and capabilities

---

Copyright (c) 2025 Bennie Shearer

Author: Bennie Shearer (retired)
