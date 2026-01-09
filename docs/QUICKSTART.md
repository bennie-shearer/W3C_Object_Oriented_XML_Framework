# W3C Object Oriented XML Framework - Quick Start Guide
Version 4.2.8

**Get started with W3C Object Oriented XML Framework in minutes**

## Installation

### Option 1: CMake Integration

Add to your `CMakeLists.txt`:

```cmake
add_subdirectory(xml_framework_v3)
target_link_libraries(your_app PRIVATE xml_framework)
```

### Option 2: Direct Include

Copy `include/xml_framework.hpp` and `src/xml_framework.cpp` to your project:

```cpp
#include "xml_framework.hpp"
```

Compile with:
```bash
g++ -std=c++20 -o myapp myapp.cpp xml_framework.cpp -pthread
```

## Your First XML Program

### Parsing XML

```cpp
#include "xml_framework.hpp"
#include <iostream>

using namespace xml;

int main() {
    std::string xmlStr = R"(
        <books>
            <book isbn="123">
                <title>C++ Programming</title>
                <author>John Doe</author>
            </book>
            <book isbn="456">
                <title>XML Processing</title>
                <author>Jane Smith</author>
            </book>
        </books>
    )";
    
    auto result = XmlParser::parse(xmlStr);
    
    if (result.isSuccess()) {
        auto& doc = result.value();
        std::cout << "Parsed successfully!\n";
        
        // Access root element
        auto root = doc.root();
        std::cout << "Root element: " << root->name() << "\n";
        
        // Find all books
        auto books = root->findAll("book");
        std::cout << "Found " << books.size() << " books\n";
        
        for (auto& book : books) {
            std::cout << "\nBook ISBN: " << book->attribute("isbn") << "\n";
            std::cout << "Title: " << book->getChild("title")->getText() << "\n";
            std::cout << "Author: " << book->getChild("author")->getText() << "\n";
        }
    } else {
        std::cerr << "Parse error: " << result.error().message() << "\n";
    }
    
    return 0;
}
```

### Creating XML Programmatically

```cpp
#include "xml_framework.hpp"
#include <iostream>

using namespace xml;

int main() {
    // Create document
    XmlDocument doc;
    
    // Create root element
    auto root = std::make_shared<XmlElement>("catalog");
    doc.setRoot(root);
    
    // Add a product
    auto product = std::make_shared<XmlElement>("product");
    product->setAttribute("id", "P001");
    product->setAttribute("category", "electronics");
    
    auto name = std::make_shared<XmlElement>("name");
    name->addText("Laptop Computer");
    product->addChild(name);
    
    auto price = std::make_shared<XmlElement>("price");
    price->setAttribute("currency", "USD");
    price->addText("999.99");
    product->addChild(price);
    
    root->addChild(product);
    
    // Serialize with pretty printing
    std::cout << doc.serializePretty() << "\n";
    
    return 0;
}
```

Output:
```xml
<?xml version="1.0" encoding="UTF-8"?>
<catalog>
  <product id="P001" category="electronics">
    <name>Laptop Computer</name>
    <price currency="USD">999.99</price>
  </product>
</catalog>
```

### Using XPath Queries

```cpp
#include "xml_framework.hpp"
#include <iostream>

using namespace xml;

int main() {
    std::string xmlStr = R"(
        <store>
            <products>
                <product id="1" type="book" price="19.99">
                    <name>XML Handbook</name>
                </product>
                <product id="2" type="software" price="49.99">
                    <name>XML Editor</name>
                </product>
                <product id="3" type="book" price="29.99">
                    <name>C++ Guide</name>
                </product>
            </products>
        </store>
    )";
    
    auto result = XmlParser::parse(xmlStr);
    auto& doc = result.value();
    
    // Query all products
    auto allProducts = doc.query("/store/products/product");
    std::cout << "Total products: " << allProducts.size() << "\n";
    
    // Query only books
    auto books = doc.query("/store/products/product[@type='book']");
    std::cout << "\nBooks:\n";
    for (auto& book : books) {
        std::cout << "  - " << book->getChild("name")->getText() 
                  << " ($" << book->attribute("price") << ")\n";
    }
    
    // Query specific product
    auto product2 = doc.query("/store/products/product[@id='2']");
    if (!product2.empty()) {
        std::cout << "\nProduct #2: " << product2[0]->getChild("name")->getText() << "\n";
    }
    
    return 0;
}
```

### Loading from File

```cpp
#include "xml_framework.hpp"
#include <iostream>

using namespace xml;

int main() {
    auto result = XmlParser::loadFromFile("config.xml");
    
    if (result.isSuccess()) {
        auto& doc = result.value();
        // Process document...
        
        // Save modifications
        doc.saveToFile("config_modified.xml");
    } else {
        std::cerr << "Failed to load: " << result.error().message() << "\n";
    }
    
    return 0;
}
```

### Streaming Large Files

For large XML files, use the SAX-style streaming parser:

```cpp
#include "xml_framework.hpp"
#include <iostream>
#include <fstream>

using namespace xml;
using namespace xml::stream;

int main() {
    std::ifstream file("large_data.xml");
    XmlStreamReader reader(file);
    
    int itemCount = 0;
    
    reader.onStartElement([&](const std::string& name, 
                              const std::unordered_map<std::string, std::string>& attrs) {
        if (name == "item") {
            itemCount++;
            std::cout << "Processing item #" << itemCount;
            if (attrs.count("id")) {
                std::cout << " (id=" << attrs.at("id") << ")";
            }
            std::cout << "\n";
        }
    });
    
    reader.parse();
    
    std::cout << "\nTotal items processed: " << itemCount << "\n";
    
    return 0;
}
```

### Validating XML

```cpp
#include "xml_framework.hpp"
#include <iostream>

using namespace xml;
using namespace xml::validation;

int main() {
    // Define schema
    XmlSchema schema;
    
    schema.defineElement("user")
          .requireAttribute("id", DataType::Integer)
          .requireChild("username")
          .requireChild("email")
          .optionalChild("phone");
    
    // Parse and validate
    std::string xmlStr = R"(<user id="123"><username>john</username><email>john@example.com</email></user>)";
    auto result = XmlParser::parse(xmlStr);
    
    auto validation = schema.validate(result.value());
    
    if (validation.isValid()) {
        std::cout << "Document is valid!\n";
    } else {
        std::cout << "Validation errors:\n";
        for (const auto& error : validation.errors()) {
            std::cout << "  - " << error << "\n";
        }
    }
    
    return 0;
}
```

### JSON Conversion

```cpp
#include "xml_framework.hpp"
#include <iostream>

using namespace xml;
using namespace xml::json;

int main() {
    // XML to JSON
    std::string xmlStr = R"(<person><name>John</name><age>30</age></person>)";
    auto result = XmlParser::parse(xmlStr);
    
    XmlToJson toJson;
    toJson.setPrettyPrint(true);
    std::string json = toJson.convert(result.value());
    
    std::cout << "JSON output:\n" << json << "\n\n";
    
    // JSON to XML
    std::string jsonStr = R"({"config":{"setting1":"value1","setting2":"value2"}})";
    
    JsonToXml toXml;
    auto xmlResult = toXml.convert(jsonStr);
    
    if (xmlResult.isSuccess()) {
        std::cout << "XML output:\n" << xmlResult.value().serializePretty() << "\n";
    }
    
    return 0;
}
```

## Next Steps

- Read the [API Reference](API_REFERENCE.md) for complete documentation
- See [examples/](../examples/) for more code samples
- Check [SECURITY_GUIDE.md](SECURITY_GUIDE.md) for security best practices
- Review [XPATH_GUIDE.md](XPATH_GUIDE.md) for advanced queries

## Common Patterns

### Error Handling

```cpp
auto result = XmlParser::parse(xmlStr);

// Pattern 1: Check and access
if (result.isSuccess()) {
    auto& doc = result.value();
    // Use doc...
} else {
    std::cerr << result.error().message() << "\n";
}

// Pattern 2: Monadic operations
result.onSuccess([](XmlDocument& doc) {
    std::cout << "Success!\n";
}).onError([](const XmlError& err) {
    std::cerr << "Error: " << err.message() << "\n";
});

// Pattern 3: Map transformation
result.map([](XmlDocument& doc) {
    return doc.root()->name();  // Extract just the root name
});
```

### Element Iteration

```cpp
// Iterate direct children
for (auto& child : root->children()) {
    std::cout << child->name() << "\n";
}

// Iterate with filter
for (auto& item : root->findAll("item")) {
    std::cout << item->attribute("id") << "\n";
}

// Recursive iteration
root->visit([](XmlElement& elem, int depth) {
    std::cout << std::string(depth * 2, ' ') << elem.name() << "\n";
});
```

### Modifying Documents

```cpp
// Add elements
auto newChild = std::make_shared<XmlElement>("newChild");
root->addChild(newChild);

// Modify attributes
element->setAttribute("status", "updated");
element->removeAttribute("oldAttr");

// Modify text
element->clearText();
element->addText("New content");

// Remove elements
root->removeChild(childToRemove);
root->clearChildren();
```

## Building and Testing

```bash
# Build
mkdir build && cd build
cmake ..
cmake --build .

# Run tests
./test_xml_v3

# Run examples
./examples
```

---

**XML Framework v3.0** - Production-Ready XML Processing for C++20

Copyright (c) 2025 Bennie Shearer | MIT License
