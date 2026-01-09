# W3C Object Oriented XML Framework - Streaming Parser Guide
Version 4.2.8

**Processing Large XML Files with Minimal Memory**

## Overview

The SAX-style streaming parser in XML Framework v3.0 allows you to process large XML files without loading the entire document into memory. This is ideal for:

- Processing multi-gigabyte XML files
- Real-time data streams
- Memory-constrained environments
- Event-driven processing

## Basic Usage

### Setting Up the Stream Reader

```cpp
#include "xml_framework.hpp"
#include <fstream>

using namespace xml;
using namespace xml::stream;

int main() {
    std::ifstream file("large_data.xml");
    
    if (!file) {
        std::cerr << "Failed to open file\n";
        return 1;
    }
    
    XmlStreamReader reader(file);
    
    // Set up event handlers...
    
    reader.parse();
    
    return 0;
}
```

### From String Input

```cpp
std::string xmlData = loadXmlFromNetwork();
std::istringstream input(xmlData);

XmlStreamReader reader(input);
// ...
reader.parse();
```

## Event Handlers

### Document Events

```cpp
reader.onStartDocument([]() {
    std::cout << "Document started\n";
});

reader.onEndDocument([]() {
    std::cout << "Document ended\n";
});
```

### Element Events

```cpp
reader.onStartElement([](const std::string& name,
                         const std::unordered_map<std::string, std::string>& attrs) {
    std::cout << "Start element: " << name << "\n";
    
    for (const auto& [key, value] : attrs) {
        std::cout << "  Attribute: " << key << " = " << value << "\n";
    }
});

reader.onEndElement([](const std::string& name) {
    std::cout << "End element: " << name << "\n";
});
```

### Content Events

```cpp
reader.onCharacters([](const std::string& text) {
    // Note: text may include whitespace
    std::string trimmed = xml::trim(text);
    if (!trimmed.empty()) {
        std::cout << "Text: " << trimmed << "\n";
    }
});

reader.onCData([](const std::string& content) {
    std::cout << "CDATA: " << content << "\n";
});

reader.onComment([](const std::string& content) {
    std::cout << "Comment: " << content << "\n";
});

reader.onProcessingInstruction([](const std::string& target,
                                  const std::string& data) {
    std::cout << "PI: " << target << " - " << data << "\n";
});
```

### Error Handling

```cpp
reader.onError([](const XmlError& error) {
    std::cerr << "Parse error: " << error.message() << "\n";
    std::cerr << "  Line: " << error.line() << "\n";
    std::cerr << "  Column: " << error.column() << "\n";
});
```

## Complete Example

### Processing Orders

```cpp
#include "xml_framework.hpp"
#include <fstream>
#include <vector>

using namespace xml;
using namespace xml::stream;

struct Order {
    std::string id;
    std::string customer;
    double total = 0;
    int itemCount = 0;
};

int main() {
    std::ifstream file("orders.xml");
    XmlStreamReader reader(file);
    
    std::vector<Order> orders;
    Order currentOrder;
    std::string currentElement;
    bool inOrder = false;
    bool inItem = false;
    
    reader.onStartElement([&](const std::string& name, const auto& attrs) {
        currentElement = name;
        
        if (name == "order") {
            inOrder = true;
            currentOrder = Order{};
            if (attrs.count("id")) {
                currentOrder.id = attrs.at("id");
            }
        }
        else if (name == "item" && inOrder) {
            inItem = true;
            currentOrder.itemCount++;
            if (attrs.count("price")) {
                currentOrder.total += std::stod(attrs.at("price"));
            }
        }
    });
    
    reader.onEndElement([&](const std::string& name) {
        if (name == "order") {
            orders.push_back(currentOrder);
            inOrder = false;
        }
        else if (name == "item") {
            inItem = false;
        }
        currentElement.clear();
    });
    
    reader.onCharacters([&](const std::string& text) {
        std::string trimmed = xml::trim(text);
        if (trimmed.empty()) return;
        
        if (currentElement == "customer" && inOrder) {
            currentOrder.customer = trimmed;
        }
    });
    
    reader.parse();
    
    // Process results
    std::cout << "Processed " << orders.size() << " orders\n";
    for (const auto& order : orders) {
        std::cout << "Order " << order.id 
                  << ": " << order.customer
                  << " - " << order.itemCount << " items"
                  << " - $" << order.total << "\n";
    }
    
    return 0;
}
```

### Counting Elements

```cpp
#include "xml_framework.hpp"
#include <fstream>
#include <unordered_map>

using namespace xml::stream;

int main() {
    std::ifstream file("data.xml");
    XmlStreamReader reader(file);
    
    std::unordered_map<std::string, size_t> elementCounts;
    size_t totalElements = 0;
    
    reader.onStartElement([&](const std::string& name, const auto&) {
        elementCounts[name]++;
        totalElements++;
        
        // Progress indicator
        if (totalElements % 100000 == 0) {
            std::cout << "Processed " << totalElements << " elements...\n";
        }
    });
    
    reader.parse();
    
    std::cout << "\nElement Statistics:\n";
    std::cout << "Total elements: " << totalElements << "\n\n";
    
    for (const auto& [name, count] : elementCounts) {
        std::cout << name << ": " << count << "\n";
    }
    
    return 0;
}
```

### Filtering and Extraction

```cpp
#include "xml_framework.hpp"
#include <fstream>
#include <vector>

using namespace xml::stream;

int main() {
    std::ifstream file("products.xml");
    XmlStreamReader reader(file);
    
    std::vector<std::string> expensiveProducts;
    std::string currentName;
    bool isExpensive = false;
    
    reader.onStartElement([&](const std::string& name, const auto& attrs) {
        if (name == "product") {
            isExpensive = false;
            if (attrs.count("price")) {
                double price = std::stod(attrs.at("price"));
                isExpensive = (price > 100.0);
            }
        }
        else if (name == "name") {
            currentName.clear();
        }
    });
    
    reader.onCharacters([&](const std::string& text) {
        currentName += text;
    });
    
    reader.onEndElement([&](const std::string& name) {
        if (name == "name" && isExpensive) {
            std::string trimmed = xml::trim(currentName);
            if (!trimmed.empty()) {
                expensiveProducts.push_back(trimmed);
            }
        }
    });
    
    reader.parse();
    
    std::cout << "Expensive products (>$100):\n";
    for (const auto& product : expensiveProducts) {
        std::cout << "  - " << product << "\n";
    }
    
    return 0;
}
```

## Advanced Features

### Custom Buffer Size

```cpp
// Default buffer is 8KB
XmlStreamReader reader(file);

// Custom buffer size (e.g., 64KB for better I/O performance)
XmlStreamReader reader(file, 65536);
```

### Early Termination

Stop parsing when a condition is met:

```cpp
std::string targetValue;
bool found = false;

reader.onStartElement([&](const std::string& name, const auto& attrs) {
    if (name == "target" && attrs.count("id") && attrs.at("id") == "12345") {
        found = true;
        reader.stop();  // Stop parsing
    }
});

reader.parse();

if (found) {
    std::cout << "Found target element!\n";
}
```

### Error Recovery

```cpp
bool hasErrors = false;

reader.onError([&](const XmlError& error) {
    hasErrors = true;
    std::cerr << "Error at line " << error.line() << ": " 
              << error.message() << "\n";
    // Continue parsing if possible
});

reader.parse();

if (reader.hasError()) {
    std::cout << "Parsing completed with errors\n";
}
```

### State Machine Pattern

For complex XML structures, use a state machine:

```cpp
enum class State {
    Initial,
    InCatalog,
    InProduct,
    InProductName,
    InProductPrice
};

State currentState = State::Initial;
Product currentProduct;

reader.onStartElement([&](const std::string& name, const auto& attrs) {
    switch (currentState) {
        case State::Initial:
            if (name == "catalog") currentState = State::InCatalog;
            break;
            
        case State::InCatalog:
            if (name == "product") {
                currentState = State::InProduct;
                currentProduct = Product{};
                if (attrs.count("id")) {
                    currentProduct.id = attrs.at("id");
                }
            }
            break;
            
        case State::InProduct:
            if (name == "name") currentState = State::InProductName;
            else if (name == "price") currentState = State::InProductPrice;
            break;
            
        default:
            break;
    }
});

reader.onEndElement([&](const std::string& name) {
    switch (currentState) {
        case State::InProductName:
            currentState = State::InProduct;
            break;
        case State::InProductPrice:
            currentState = State::InProduct;
            break;
        case State::InProduct:
            if (name == "product") {
                products.push_back(currentProduct);
                currentState = State::InCatalog;
            }
            break;
        case State::InCatalog:
            if (name == "catalog") currentState = State::Initial;
            break;
        default:
            break;
    }
});
```

## Performance Tips

### 1. Minimize Work in Handlers

```cpp
// BAD - expensive operation in handler
reader.onCharacters([&](const std::string& text) {
    database.insert(text);  // Slow!
});

// GOOD - batch operations
std::vector<std::string> buffer;
reader.onCharacters([&](const std::string& text) {
    buffer.push_back(text);
    if (buffer.size() >= 1000) {
        database.insertBatch(buffer);
        buffer.clear();
    }
});
```

### 2. Use String References

The handlers receive strings by const reference - avoid unnecessary copies:

```cpp
// Store references or copies only when needed
reader.onStartElement([&](const std::string& name, const auto& attrs) {
    if (name == "target") {
        // Only copy when necessary
        savedName = name;
    }
});
```

### 3. Pre-allocate Containers

```cpp
std::vector<Record> records;
records.reserve(expectedCount);  // Pre-allocate
```

### 4. Use Appropriate Buffer Size

For large files, increase buffer size:

```cpp
// Larger buffer = fewer I/O operations
XmlStreamReader reader(file, 1024 * 1024);  // 1MB buffer
```

## Memory Usage

The streaming parser maintains minimal state:

- Input buffer (configurable, default 8KB)
- Element name stack (for end tag matching)
- Attribute map (cleared after each element)

For a 1GB XML file, memory usage remains constant regardless of file size.

## Comparison: DOM vs SAX

| Feature | DOM (XmlParser) | SAX (XmlStreamReader) |
|---------|-----------------|------------------------|
| Memory | Entire document | Constant (buffer only) |
| Random Access | Yes | No |
| Modify Document | Yes | No (read-only) |
| Best For | Small-medium files | Large files, streaming |
| Navigation | Arbitrary | Forward-only |

## When to Use Streaming

Use streaming when:
- File size exceeds available memory
- You need only specific elements
- Processing data as it arrives
- Counting or aggregating data
- Building external index/database

Use DOM when:
- Random access needed
- Document modification needed
- Complex queries required
- File fits comfortably in memory

---

**XML Framework v3.0 Enterprise Edition**

Copyright (c) 2025 Bennie Shearer | MIT License
