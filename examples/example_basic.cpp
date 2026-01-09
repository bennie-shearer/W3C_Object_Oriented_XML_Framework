/**
 * @file xml_examples.cpp
 * @brief Comprehensive Examples for XML Framework v4.2.8 Enterprise Edition
 * @version 4.2.8
 * @date 2026-01-09
 * 
 * @copyright Copyright (c) 2025 Bennie Shearer
 * MIT License
 * 
 * @author Bennie Shearer (retired)
 * 
 * Build Commands:
 *   Linux/macOS: g++ -std=c++20 -o xml_examples xml_examples.cpp ../src/xml_framework.cpp -I../include
 *   Windows:     g++ -std=c++20 -o xml_examples.exe xml_examples.cpp ../src/xml_framework.cpp -I../include
 */

#include "xml_framework.hpp"
#include <iostream>
#include <sstream>
#include <fstream>

using namespace xml;

// =============================================================================
// Helper Functions
// =============================================================================

void printSection(const std::string& title) {
    std::cout << "\n" << std::string(60, '=') << "\n";
    std::cout << "  " << title << "\n";
    std::cout << std::string(60, '=') << "\n\n";
}

void printSubsection(const std::string& title) {
    std::cout << "\n--- " << title << " ---\n\n";
}

// =============================================================================
// Example 1: Basic XML Parsing and Serialization
// =============================================================================

void basicParsingExample() {
    printSection("Example 1: Basic XML Parsing and Serialization");
    
    std::string xmlContent = R"(<?xml version="1.0" encoding="UTF-8"?>
<library name="City Library">
    <book isbn="978-0-123456-78-9">
        <title>The C++ Programming Language</title>
        <author>Bjarne Stroustrup</author>
        <year>2013</year>
        <price currency="USD">59.99</price>
    </book>
    <book isbn="978-0-987654-32-1">
        <title>Effective Modern C++</title>
        <author>Scott Meyers</author>
        <year>2014</year>
        <price currency="USD">49.99</price>
    </book>
</library>)";
    
    // Parse the XML
    auto result = XmlDocument::parse(xmlContent);
    
    if (result.isSuccess()) {
        auto& doc = result.value();
        
        std::cout << "Document parsed successfully!\n\n";
        
        // Access root element
        auto root = doc.root();
        std::cout << "Library: " << root->attribute("name") << "\n\n";
        
        // Iterate through books
        auto books = root->findAll("book");
        std::cout << "Books in library: " << books.size() << "\n\n";
        
        for (const auto& book : books) {
            std::cout << "Book: " << book->attribute("isbn") << "\n";
            
            auto title = book->getChild("title");
            auto author = book->getChild("author");
            auto year = book->getChild("year");
            
            if (title) std::cout << "  Title:  " << title->getText() << "\n";
            if (author) std::cout << "  Author: " << author->getText() << "\n";
            if (year) std::cout << "  Year:   " << year->getText() << "\n";
            std::cout << "\n";
        }
        
        // Serialize back to XML
        printSubsection("Serialized Output");
        std::cout << doc.serialize() << "\n";
    } else {
        std::cerr << "Parse error: " << result.error().message << "\n";
    }
}

// =============================================================================
// Example 2: Creating XML Documents Programmatically
// =============================================================================

void documentCreationExample() {
    printSection("Example 2: Creating XML Documents Programmatically");
    
    // Create a new document
    XmlDocument doc;
    doc.setVersion("1.0");
    doc.setEncoding("UTF-8");
    
    // Create root element
    auto root = std::make_shared<XmlElement>("employees");
    root->setAttribute("company", "TechCorp");
    root->setAttribute("department", "Engineering");
    
    // Add employees
    for (int i = 1; i <= 3; ++i) {
        auto employee = std::make_shared<XmlElement>("employee");
        employee->setAttribute("id", std::to_string(i));
        
        auto name = std::make_shared<XmlElement>("name");
        name->addText("Employee " + std::to_string(i));
        employee->addChild(name);
        
        auto role = std::make_shared<XmlElement>("role");
        role->addText(i == 1 ? "Senior Developer" : (i == 2 ? "Developer" : "Junior Developer"));
        employee->addChild(role);
        
        auto salary = std::make_shared<XmlElement>("salary");
        salary->setAttribute("currency", "USD");
        salary->addText(std::to_string(50000 + (i * 10000)));
        employee->addChild(salary);
        
        root->addChild(employee);
    }
    
    doc.setRoot(root);
    
    // Output the document
    std::cout << doc.serialize() << "\n";
}

// =============================================================================
// Example 3: XPath-like Queries
// =============================================================================

void queryExample() {
    printSection("Example 3: Element Queries");
    
    std::string xmlContent = R"(<catalog>
    <product category="electronics" featured="true">
        <name>Laptop</name>
        <price>999.99</price>
    </product>
    <product category="electronics" featured="false">
        <name>Mouse</name>
        <price>29.99</price>
    </product>
    <product category="books" featured="true">
        <name>C++ Guide</name>
        <price>49.99</price>
    </product>
    <product category="clothing" featured="false">
        <name>T-Shirt</name>
        <price>19.99</price>
    </product>
</catalog>)";
    
    auto result = XmlDocument::parse(xmlContent);
    if (!result.isSuccess()) return;
    
    auto& doc = result.value();
    
    // Find all products
    printSubsection("All Products");
    auto products = doc.root()->findAll("product");
    for (const auto& product : products) {
        auto name = product->getChild("name");
        std::cout << "- " << (name ? name->getText() : "Unknown") << "\n";
    }
    
    // Find featured products using predicate
    printSubsection("Featured Products");
    auto featured = doc.root()->findAllIf([](const std::shared_ptr<XmlElement>& elem) {
        return elem->tag() == "product" && elem->attribute("featured") == "true";
    });
    for (const auto& product : featured) {
        auto name = product->getChild("name");
        std::cout << "- " << (name ? name->getText() : "Unknown") << "\n";
    }
    
    // Find products by category
    printSubsection("Electronics Products");
    auto electronics = doc.root()->findAllIf([](const std::shared_ptr<XmlElement>& elem) {
        return elem->tag() == "product" && elem->attribute("category") == "electronics";
    });
    for (const auto& product : electronics) {
        auto name = product->getChild("name");
        auto price = product->getChild("price");
        std::cout << "- " << (name ? name->getText() : "Unknown") 
                  << ": $" << (price ? price->getText() : "0") << "\n";
    }
    
    // Recursive search
    printSubsection("All Names (Recursive)");
    auto names = doc.root()->findAllRecursive("name");
    for (const auto& name : names) {
        std::cout << "- " << name->getText() << "\n";
    }
}

// =============================================================================
// Example 4: JSON Conversion
// =============================================================================

void jsonConversionExample() {
    printSection("Example 4: JSON Conversion");
    
    std::string xmlContent = R"(<person id="123">
    <name>John Doe</name>
    <email>john@example.com</email>
    <address>
        <street>123 Main St</street>
        <city>Anytown</city>
        <country>USA</country>
    </address>
    <phones>
        <phone type="home">555-1234</phone>
        <phone type="work">555-5678</phone>
    </phones>
</person>)";
    
    auto result = XmlDocument::parse(xmlContent);
    if (!result.isSuccess()) return;
    
    // Convert to JSON
    printSubsection("XML to JSON");
    json::XmlToJson::Options jsonOpts;
    jsonOpts.prettyPrint = true;
    jsonOpts.indentSize = 2;
    
    std::string jsonOutput = json::XmlToJson::convert(result.value(), jsonOpts);
    std::cout << jsonOutput << "\n";
    
    // Convert JSON back to XML
    printSubsection("JSON to XML");
    std::string simpleJson = R"({"user": {"name": "Alice", "age": "30", "active": "true"}})";
    
    auto xmlResult = json::JsonToXml::convert(simpleJson);
    if (xmlResult.isSuccess()) {
        std::cout << xmlResult.value().serialize() << "\n";
    }
}

// =============================================================================
// Example 5: Document Validation Schema
// =============================================================================

void validationExample() {
    printSection("Example 5: Schema Validation");
    
    // Define a schema
    validation::XmlSchema schema;
    schema.setRootElement("order")
          .defineElement("order")
          .requireAttribute("order", "id")
          .requireChild("order", "customer")
          .requireChild("order", "items")
          .defineElement("customer")
          .requireChild("customer", "name")
          .optionalChild("customer", "email")
          .defineElement("items")
          .requireChild("items", "item");
    
    // Valid document
    std::string validXml = R"(<order id="12345">
    <customer>
        <name>John Doe</name>
        <email>john@example.com</email>
    </customer>
    <items>
        <item>Product A</item>
        <item>Product B</item>
    </items>
</order>)";
    
    auto result = XmlDocument::parse(validXml);
    if (result.isSuccess()) {
        auto validationResult = schema.validate(result.value());
        
        if (validationResult.valid) {
            std::cout << "Document is VALID according to schema\n";
        } else {
            std::cout << "Document is INVALID:\n";
            for (const auto& error : validationResult.errors) {
                std::cout << "  - " << error.message << "\n";
            }
        }
    }
    
    // Invalid document (missing required elements)
    printSubsection("Invalid Document Test");
    std::string invalidXml = R"(<order>
    <customer>
        <email>john@example.com</email>
    </customer>
</order>)";
    
    auto invalidResult = XmlDocument::parse(invalidXml);
    if (invalidResult.isSuccess()) {
        auto validationResult = schema.validate(invalidResult.value());
        
        if (validationResult.valid) {
            std::cout << "Document is VALID\n";
        } else {
            std::cout << "Document is INVALID (as expected):\n";
            for (const auto& error : validationResult.errors) {
                std::cout << "  - " << error.message << "\n";
            }
        }
    }
}

// =============================================================================
// Example 6: Security Sanitization
// =============================================================================

void securityExample() {
    printSection("Example 6: Security Sanitization");
    
    // Potentially dangerous input
    std::string dangerousXml = R"xml(<page>
    <div onclick="stealCookies()" onmouseover="evil()">
        Click me!
    </div>
    <script>alert('XSS')</script>
    <a href="javascript:attack()">Link</a>
    <img src="normal.jpg" onerror="hack()"/>
    <p>Safe content here</p>
</page>)xml";
    
    auto result = XmlDocument::parse(dangerousXml);
    if (!result.isSuccess()) return;
    
    printSubsection("Original (Dangerous) Document");
    std::cout << result.value().serialize() << "\n";
    
    // Sanitize the document
    printSubsection("Sanitized Document");
    auto sanitized = security::XmlSanitizer::sanitized(result.value());
    std::cout << sanitized.serialize() << "\n";
    
    std::cout << "\nNote: Event handlers, script tags, and javascript URLs have been removed.\n";
}

// =============================================================================
// Example 7: Document Transformations
// =============================================================================

void transformationExample() {
    printSection("Example 7: Document Transformations");
    
    std::string xmlContent = R"(<data>
    <!-- This is a comment -->
    <old_tag>Value 1</old_tag>
    <old_tag>Value 2</old_tag>
    <other>lowercase text</other>
</data>)";
    
    auto result = XmlDocument::parse(xmlContent);
    if (!result.isSuccess()) return;
    
    printSubsection("Original Document");
    std::cout << result.value().serialize() << "\n";
    
    // Transform: rename tags and remove comments
    transform::XmlTransformer transformer;
    transformer.onElement("old_tag", [](XmlElement& elem) {
        elem.setTag("new_tag");
    });
    transformer.onText([](const std::string& text) {
        std::string upper;
        for (char c : text) {
            upper += static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
        }
        return upper;
    });
    transformer.removeComments(true);
    
    transformer.apply(result.value());
    
    printSubsection("Transformed Document");
    std::cout << result.value().serialize() << "\n";
}

// =============================================================================
// Example 8: Document Comparison (Diff)
// =============================================================================

void diffExample() {
    printSection("Example 8: Document Comparison");
    
    std::string xml1 = R"(<config version="1.0">
    <setting name="debug">true</setting>
    <setting name="timeout">30</setting>
</config>)";
    
    std::string xml2 = R"(<config version="2.0">
    <setting name="debug">false</setting>
    <setting name="timeout">60</setting>
    <setting name="newfeature">enabled</setting>
</config>)";
    
    auto result1 = XmlDocument::parse(xml1);
    auto result2 = XmlDocument::parse(xml2);
    
    if (!result1.isSuccess() || !result2.isSuccess()) return;
    
    printSubsection("Document 1");
    std::cout << result1.value().serialize() << "\n";
    
    printSubsection("Document 2");
    std::cout << result2.value().serialize() << "\n";
    
    // Compare documents
    printSubsection("Changes Detected");
    auto changes = diff::XmlDiff::compare(result1.value(), result2.value());
    
    for (const auto& change : changes) {
        std::string type;
        switch (change.type) {
            case diff::ChangeType::Added:    type = "ADDED"; break;
            case diff::ChangeType::Removed:  type = "REMOVED"; break;
            case diff::ChangeType::Modified: type = "MODIFIED"; break;
            default: type = "UNKNOWN"; break;
        }
        
        std::cout << type << " at " << change.path << "\n";
        if (!change.oldValue.empty()) std::cout << "  Old: " << change.oldValue << "\n";
        if (!change.newValue.empty()) std::cout << "  New: " << change.newValue << "\n";
    }
}

// =============================================================================
// Example 9: Canonicalization (C14N)
// =============================================================================

void canonicalizationExample() {
    printSection("Example 9: XML Canonicalization (C14N)");
    
    std::string xmlContent = R"(<root   z="last"    a="first"   m="middle" >
    <child  />
    <child>  Text with   whitespace  </child>
</root>)";
    
    auto result = XmlDocument::parse(xmlContent);
    if (!result.isSuccess()) return;
    
    printSubsection("Original Document");
    std::cout << result.value().serialize() << "\n";
    
    // Canonicalize
    printSubsection("Canonicalized Document");
    std::string canonical = c14n::XmlCanonicalizer::canonicalize(result.value());
    std::cout << canonical << "\n";
    
    std::cout << "\nNote: Attributes are now sorted alphabetically.\n";
}

// =============================================================================
// Example 10: Pretty Printing and Formatting
// =============================================================================

void formattingExample() {
    printSection("Example 10: Pretty Printing and Formatting");
    
    std::string compactXml = "<root><a><b><c>deep</c></b></a><d>sibling</d></root>";
    
    auto result = XmlDocument::parse(compactXml);
    if (!result.isSuccess()) return;
    
    printSubsection("Original (Compact)");
    std::cout << result.value().serialize(false) << "\n";
    
    // Format with different options
    printSubsection("2-Space Indent");
    XmlFormatter::Options opts2;
    opts2.indentSize = 2;
    std::cout << XmlFormatter::format(result.value(), opts2) << "\n";
    
    printSubsection("4-Space Indent");
    XmlFormatter::Options opts4;
    opts4.indentSize = 4;
    std::cout << XmlFormatter::format(result.value(), opts4) << "\n";
    
    printSubsection("Tab Indent");
    XmlFormatter::Options optsTab;
    optsTab.indentSize = 1;
    optsTab.newline = "\n";
    // Custom formatting would go here
    std::cout << result.value().serialize(true) << "\n";
}

// =============================================================================
// Main Entry Point
// =============================================================================

int main() {
    std::cout << "==========================================================\n";
    std::cout << "    XML Framework v4.2.8 Enterprise Edition Examples\n";
    std::cout << "    Copyright (c) 2025 Bennie Shearer\n";
    std::cout << "==========================================================\n";
    
    basicParsingExample();
    documentCreationExample();
    queryExample();
    jsonConversionExample();
    validationExample();
    securityExample();
    transformationExample();
    diffExample();
    canonicalizationExample();
    formattingExample();
    
    std::cout << "\n==========================================================\n";
    std::cout << "    All examples completed successfully!\n";
    std::cout << "==========================================================\n";
    
    return 0;
}
