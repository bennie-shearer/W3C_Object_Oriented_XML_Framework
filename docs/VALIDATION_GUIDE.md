# W3C Object Oriented XML Framework - Validation Guide
Version 4.2.8

**Schema-Based XML Validation**

## Overview

XML Framework v3.0 includes a powerful validation framework for ensuring XML documents conform to expected structures. This is useful for:

- Input validation
- Configuration file verification
- Data integrity checking
- API request/response validation

## Basic Validation

### Defining a Schema

```cpp
#include "xml_framework.hpp"

using namespace xml;
using namespace xml::validation;

// Create schema
XmlSchema schema;

// Define element structure
schema.defineElement("person")
      .requireAttribute("id", DataType::Integer)
      .requireChild("name")
      .optionalChild("email");
```

### Validating a Document

```cpp
std::string xmlStr = R"(
<person id="123">
    <n>John Doe</n>
    <email>john@example.com</email>
</person>
)";

auto parseResult = XmlParser::parse(xmlStr);
auto validation = schema.validate(parseResult.value());

if (validation.isValid()) {
    std::cout << "Document is valid!\n";
} else {
    std::cout << "Validation errors:\n";
    for (const auto& error : validation.errors()) {
        std::cout << "  - " << error << "\n";
    }
}
```

## Data Types

### Available Types

| Type | Description | Example Valid Values |
|------|-------------|---------------------|
| `String` | Any text | "hello", "123", "" |
| `Integer` | Whole numbers | "42", "-17", "0" |
| `Float` | Decimal numbers | "3.14", "-2.5", "1e10" |
| `Boolean` | True/false | "true", "false", "1", "0" |
| `Date` | ISO date | "2025-01-15" |
| `DateTime` | ISO datetime | "2025-01-15T10:30:00" |
| `Uri` | Valid URI | "http://example.com" |
| `Any` | No type checking | Anything |

### Using Data Types

```cpp
schema.defineElement("product")
      .requireAttribute("id", DataType::Integer)
      .requireAttribute("price", DataType::Float)
      .requireAttribute("active", DataType::Boolean)
      .optionalAttribute("url", DataType::Uri);
```

## Element Definitions

### Required vs Optional

```cpp
schema.defineElement("user")
      // Required - must be present
      .requireAttribute("id")
      .requireChild("username")
      
      // Optional - may be present
      .optionalAttribute("role")
      .optionalChild("bio");
```

### Multiple Elements

Define multiple element types:

```cpp
schema.defineElement("config")
      .requireChild("database")
      .optionalChild("cache");

schema.defineElement("database")
      .requireAttribute("host", DataType::String)
      .requireAttribute("port", DataType::Integer)
      .optionalAttribute("ssl", DataType::Boolean);

schema.defineElement("cache")
      .requireAttribute("enabled", DataType::Boolean)
      .optionalAttribute("ttl", DataType::Integer);
```

### Occurrence Constraints

```cpp
schema.defineElement("items")
      .requireChild("item")
      .setOccurrences(1, 100);  // Min 1, max 100 items
```

## Complete Example

### User Registration Schema

```cpp
#include "xml_framework.hpp"
#include <iostream>

using namespace xml;
using namespace xml::validation;

XmlSchema createUserSchema() {
    XmlSchema schema;
    
    // Root element
    schema.defineElement("registration")
          .requireChild("user")
          .optionalChild("preferences");
    
    // User element
    schema.defineElement("user")
          .requireAttribute("id", DataType::Integer)
          .requireChild("username")
          .requireChild("email")
          .requireChild("password")
          .optionalChild("profile");
    
    // Username constraints
    schema.defineElement("username")
          .setOccurrences(1, 1);
    
    // Email (should be valid format)
    schema.defineElement("email")
          .setOccurrences(1, 1);
    
    // Profile section
    schema.defineElement("profile")
          .optionalChild("firstName")
          .optionalChild("lastName")
          .optionalChild("phone")
          .optionalChild("address");
    
    // Preferences
    schema.defineElement("preferences")
          .optionalChild("newsletter")
          .optionalChild("notifications");
    
    return schema;
}

int main() {
    auto schema = createUserSchema();
    
    std::string validXml = R"(
    <registration>
        <user id="1001">
            <username>johndoe</username>
            <email>john@example.com</email>
            <password>securepass123</password>
            <profile>
                <firstName>John</firstName>
                <lastName>Doe</lastName>
            </profile>
        </user>
        <preferences>
            <newsletter>true</newsletter>
        </preferences>
    </registration>
    )";
    
    auto result = XmlParser::parse(validXml);
    auto validation = schema.validate(result.value());
    
    if (validation.isValid()) {
        std::cout << "Registration data is valid!\n";
    } else {
        std::cout << "Validation failed:\n";
        for (const auto& err : validation.errors()) {
            std::cout << "  Error: " << err << "\n";
        }
    }
    
    return 0;
}
```

### Configuration File Schema

```cpp
XmlSchema createConfigSchema() {
    XmlSchema schema;
    
    schema.defineElement("configuration")
          .requireChild("app")
          .requireChild("database")
          .optionalChild("logging")
          .optionalChild("cache");
    
    schema.defineElement("app")
          .requireAttribute("name", DataType::String)
          .requireAttribute("version", DataType::String)
          .optionalAttribute("debug", DataType::Boolean);
    
    schema.defineElement("database")
          .requireAttribute("driver", DataType::String)
          .requireChild("connection");
    
    schema.defineElement("connection")
          .requireAttribute("host", DataType::String)
          .requireAttribute("port", DataType::Integer)
          .requireAttribute("database", DataType::String)
          .optionalAttribute("username", DataType::String)
          .optionalAttribute("password", DataType::String);
    
    schema.defineElement("logging")
          .requireAttribute("level", DataType::String)
          .optionalAttribute("file", DataType::String);
    
    schema.defineElement("cache")
          .requireAttribute("enabled", DataType::Boolean)
          .optionalAttribute("ttl", DataType::Integer)
          .optionalAttribute("maxSize", DataType::Integer);
    
    return schema;
}
```

## Validation Results

### Checking Results

```cpp
auto validation = schema.validate(doc);

// Simple check
if (validation.isValid()) {
    // Process valid document
}

// Detailed error handling
if (!validation.isValid()) {
    std::cerr << "Found " << validation.errors().size() << " errors:\n";
    for (const auto& error : validation.errors()) {
        std::cerr << "  - " << error << "\n";
    }
}

// Check warnings too
if (!validation.warnings().empty()) {
    std::cout << "Warnings:\n";
    for (const auto& warning : validation.warnings()) {
        std::cout << "  - " << warning << "\n";
    }
}
```

### Error Messages

Typical error messages:

```
Required attribute 'id' missing on element 'user'
Required child element 'username' missing in 'user'
Attribute 'port' on element 'database' is not a valid Integer
Element 'item' occurs 150 times, maximum allowed is 100
Unknown element 'extra' found in 'user'
```

## Custom Validation

### Combining with Programmatic Checks

```cpp
ValidationResult customValidate(const XmlDocument& doc, 
                               const XmlSchema& schema) {
    // First, run schema validation
    auto result = schema.validate(doc);
    
    if (!result.isValid()) {
        return result;
    }
    
    // Then add custom checks
    std::vector<std::string> errors;
    
    auto root = doc.root();
    
    // Custom: email must contain @
    auto emails = root->findAllRecursive("email");
    for (auto& email : emails) {
        std::string value = email->getText();
        if (value.find('@') == std::string::npos) {
            errors.push_back("Invalid email format: " + value);
        }
    }
    
    // Custom: password minimum length
    auto passwords = root->findAllRecursive("password");
    for (auto& pwd : passwords) {
        if (pwd->getText().length() < 8) {
            errors.push_back("Password must be at least 8 characters");
        }
    }
    
    // Return combined result
    if (!errors.empty()) {
        return ValidationResult(false, errors, {});
    }
    
    return result;
}
```

### Reusable Validators

```cpp
class EmailValidator {
public:
    static bool isValid(const std::string& email) {
        // Simple check - contains @ and .
        auto atPos = email.find('@');
        auto dotPos = email.rfind('.');
        return atPos != std::string::npos && 
               dotPos != std::string::npos &&
               atPos < dotPos &&
               atPos > 0 &&
               dotPos < email.length() - 1;
    }
};

class PhoneValidator {
public:
    static bool isValid(const std::string& phone) {
        // Check for digits only (simplified)
        for (char c : phone) {
            if (!std::isdigit(c) && c != '-' && c != ' ' && c != '+') {
                return false;
            }
        }
        return phone.length() >= 10;
    }
};
```

## Best Practices

### 1. Validate Early

```cpp
auto result = XmlParser::parse(input);
if (result.isError()) {
    return handleParseError(result.error());
}

auto validation = schema.validate(result.value());
if (!validation.isValid()) {
    return handleValidationError(validation);
}

// Now safe to process
processDocument(result.value());
```

### 2. Schema Per Document Type

```cpp
// Different schemas for different document types
auto userSchema = createUserSchema();
auto configSchema = createConfigSchema();
auto orderSchema = createOrderSchema();

// Choose based on root element
auto& doc = result.value();
std::string rootName = doc.root()->name();

XmlSchema* schema = nullptr;
if (rootName == "user") schema = &userSchema;
else if (rootName == "config") schema = &configSchema;
else if (rootName == "order") schema = &orderSchema;

if (schema) {
    auto validation = schema->validate(doc);
    // ...
}
```

### 3. Helpful Error Messages

```cpp
void reportValidationErrors(const ValidationResult& result,
                           std::ostream& out) {
    if (result.isValid()) {
        out << "Yes Document is valid\n";
        return;
    }
    
    out << "No Validation failed with " 
        << result.errors().size() << " error(s):\n\n";
    
    int i = 1;
    for (const auto& error : result.errors()) {
        out << "  " << i++ << ". " << error << "\n";
    }
    
    if (!result.warnings().empty()) {
        out << "\nWarnings:\n";
        for (const auto& warning : result.warnings()) {
            out << "  - " << warning << "\n";
        }
    }
}
```

### 4. Cache Schemas

```cpp
class SchemaCache {
private:
    std::unordered_map<std::string, XmlSchema> schemas_;
    
public:
    const XmlSchema& get(const std::string& name) {
        auto it = schemas_.find(name);
        if (it == schemas_.end()) {
            // Create and cache schema
            XmlSchema schema = createSchema(name);
            schemas_[name] = std::move(schema);
            return schemas_[name];
        }
        return it->second;
    }
    
private:
    XmlSchema createSchema(const std::string& name) {
        if (name == "user") return createUserSchema();
        if (name == "config") return createConfigSchema();
        // ...
        throw std::runtime_error("Unknown schema: " + name);
    }
};
```

## Limitations

The current validation framework supports:
- Required/optional attributes and children
- Data type checking
- Occurrence constraints

Not currently supported:
- Full XML Schema (XSD) parsing
- DTD validation
- Complex type inheritance
- Pattern/regex constraints (use custom validation)
- Enumeration constraints (use custom validation)

For complex validation needs, combine schema validation with custom checks.

---

**XML Framework v3.0 Enterprise Edition**

Copyright (c) 2025 Bennie Shearer | MIT License
