# W3C Object Oriented XML Framework - API Reference
Version 4.2.8

## Overview

This document provides a comprehensive API reference for the W3C Object Oriented XML Framework.

## Core Classes

### XmlDocument

The main document class for parsing and manipulating XML.

```cpp
class XmlDocument {
public:
    // Parsing
    static Result<XmlDocument> parse(const std::string& xml);
    static Result<XmlDocument> parseFile(const std::string& path);
    
    // Serialization
    std::string serialize() const;
    std::string toXmlString(bool prettyPrint = false) const;
    std::string toMinifiedXml() const;
    
    // Root access
    std::shared_ptr<XmlElement> root() const;
    void setRoot(std::shared_ptr<XmlElement> root);
    bool hasRoot() const;
    
    // Properties
    std::string version() const;
    std::string encoding() const;
    void setVersion(const std::string& v);
    void setEncoding(const std::string& e);
    
    // XPath queries
    std::vector<std::shared_ptr<XmlElement>> query(const std::string& xpath) const;
};
```

### XmlElement

Represents an XML element node.

```cpp
class XmlElement : public XmlNode {
public:
    // Construction
    explicit XmlElement(const std::string& tag);
    
    // Tag
    const std::string& tag() const;
    void setTag(const std::string& tag);
    
    // Attributes
    std::string attribute(const std::string& name) const;
    void setAttribute(const std::string& name, const std::string& value);
    bool hasAttribute(const std::string& name) const;
    void removeAttribute(const std::string& name);
    const std::map<std::string, std::string>& attributes() const;
    
    // Children
    void appendChild(std::shared_ptr<XmlNode> child);
    void removeChild(std::shared_ptr<XmlNode> child);
    size_t childCount() const;
    std::shared_ptr<XmlElement> getChild(const std::string& tag) const;
    std::vector<std::shared_ptr<XmlElement>> getChildren(const std::string& tag) const;
    
    // Text
    std::string getText() const;
    void addText(const std::string& text);
    
    // Search
    std::shared_ptr<XmlElement> findRecursive(const std::string& tag) const;
    std::vector<std::shared_ptr<XmlElement>> findAll(const std::string& tag) const;
};
```

### XmlBuilder

Fluent interface for building XML documents.

```cpp
class XmlBuilder {
public:
    explicit XmlBuilder(const std::string& rootTag);
    
    XmlBuilder& attr(const std::string& name, const std::string& value);
    XmlBuilder& text(const std::string& content);
    XmlBuilder& begin(const std::string& tag);
    XmlBuilder& end();
    XmlBuilder& element(const std::string& tag, const std::string& text);
    XmlBuilder& cdata(const std::string& content);
    XmlBuilder& comment(const std::string& content);
    
    std::shared_ptr<XmlElement> build();
    XmlDocument buildDocument();
};
```

## Streaming API

### XmlStreamReader

SAX-style event-driven parser.

```cpp
namespace streaming {
    class XmlStreamReader {
    public:
        explicit XmlStreamReader(const std::string& xml);
        
        void onStartElement(StartElementHandler handler);
        void onEndElement(EndElementHandler handler);
        void onCharacters(CharactersHandler handler);
        void addHandler(EventHandler handler);
        
        Result<void> parse();
    };
}
```

### StreamingXmlWriter

Memory-efficient XML writer.

```cpp
class StreamingXmlWriter {
public:
    StreamingXmlWriter(std::ostream& output);
    
    StreamingXmlWriter& declaration();
    StreamingXmlWriter& startElement(const std::string& tag);
    StreamingXmlWriter& endElement();
    StreamingXmlWriter& attribute(const std::string& name, const std::string& value);
    StreamingXmlWriter& text(const std::string& content);
    StreamingXmlWriter& cdata(const std::string& content);
    StreamingXmlWriter& comment(const std::string& content);
};
```

## Validation

### ValidationCallbacks

Custom validation system.

```cpp
class ValidationCallbacks {
public:
    using ElementValidator = std::function<bool(const std::shared_ptr<XmlElement>&, std::string&)>;
    using AttributeValidator = std::function<bool(const std::string&, const std::string&, std::string&)>;
    using TextValidator = std::function<bool(const std::string&, std::string&)>;
    
    void addElementValidator(const std::string& tag, ElementValidator validator);
    void addAttributeValidator(const std::string& attr, AttributeValidator validator);
    void setTextValidator(TextValidator validator);
    
    std::vector<std::string> validate(const XmlDocument& doc) const;
};
```

## Crypto and Encoding

### Base64

```cpp
namespace encoding {
    class Base64 {
    public:
        static std::string encode(const std::string& data);
        static std::string decode(const std::string& encoded);
    };
}
```

### XorCipher

```cpp
namespace crypto {
    class XorCipher {
    public:
        static std::string encrypt(const std::string& data, const std::string& key);
        static std::string decrypt(const std::string& data, const std::string& key);
        static std::string encryptBase64(const std::string& data, const std::string& key);
        static std::string decryptBase64(const std::string& data, const std::string& key);
    };
}
```

### SimpleHash

```cpp
namespace crypto {
    class SimpleHash {
    public:
        static uint64_t hash(const std::string& data);
        static std::string hashHex(const std::string& data);
    };
}
```

### DocumentSigner

```cpp
class DocumentSigner {
public:
    struct Signature {
        std::string documentHash;
        std::string timestamp;
        std::string algorithm;
    };
    
    static Signature sign(const XmlDocument& doc);
    static bool verify(const XmlDocument& doc, const Signature& sig);
};
```

## Binary XML

### BinaryXmlWriter / BinaryXmlReader

```cpp
namespace binary {
    class BinaryXmlWriter {
    public:
        std::vector<uint8_t> serialize(const XmlDocument& doc);
    };
    
    class BinaryXmlReader {
    public:
        Result<XmlDocument> deserialize(const std::vector<uint8_t>& data);
    };
}
```

## Utilities

### XmlComparator

```cpp
class XmlComparator {
public:
    struct ComparisonResult {
        bool equal;
        std::vector<std::string> differences;
        std::string summary() const;
    };
    
    static ComparisonResult compare(const XmlDocument& doc1, const XmlDocument& doc2);
};
```

### XmlTemplateEngine

```cpp
class XmlTemplateEngine {
public:
    using VariableMap = std::map<std::string, std::string>;
    
    static std::string render(const std::string& tmpl, const VariableMap& vars,
                              const std::string& startDelim = "${",
                              const std::string& endDelim = "}");
    static std::set<std::string> extractVariables(const std::string& tmpl);
};
```

---

Copyright (c) 2025-2026 Bennie Shearer. MIT License.
