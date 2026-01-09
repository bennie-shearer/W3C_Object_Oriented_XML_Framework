# W3C Object Oriented XML Framework - Security Guide
Version 4.2.8

**Best Practices for Secure XML Processing**

## Overview

XML processing can expose applications to various security vulnerabilities. XML Framework v3.0 includes built-in protections and best practices to help you process XML safely.

## Built-in Protections

### 1. XML External Entity (XXE) Prevention

XXE attacks attempt to access local files or internal network resources through maliciously crafted XML:

```xml
<?xml version="1.0"?>
<!DOCTYPE root [
  <!ENTITY xxe SYSTEM "file:///etc/passwd">
]>
<root>&xxe;</root>
```

**Protection:** XML Framework v3.0 disables external entity processing by default. DOCTYPE declarations are parsed but external entities are not resolved.

### 2. Billion Laughs Attack Prevention

Also known as XML bomb or entity expansion attack:

```xml
<?xml version="1.0"?>
<!DOCTYPE root [
  <!ENTITY x "XXXXXXXXXX">
  <!ENTITY y "&x;&x;&x;&x;&x;&x;&x;&x;&x;&x;">
  <!ENTITY z "&y;&y;&y;&y;&y;&y;&y;&y;&y;&y;">
]>
<root>&z;</root>
```

**Protection:** Entity expansion is limited to `MAX_ENTITY_EXPANSIONS` (default: 1000).

```cpp
// Configure limit if needed
XmlParser::setMaxEntityExpansions(500);
```

### 3. Deep Nesting Protection

Malicious documents can cause stack overflow with excessive nesting:

**Protection:** Parser limits depth to `MAX_DEPTH` (default: 1000).

```cpp
// Configure limit if needed
XmlParser::setMaxDepth(500);
```

### 4. Size Limits

Large content can cause memory exhaustion:

**Protections:**
- `MAX_ATTRIBUTE_LENGTH`: 65,536 bytes
- `MAX_TEXT_LENGTH`: 10 MB

## Input Sanitization

### Using XmlSanitizer

For untrusted input, use the `XmlSanitizer` class:

```cpp
#include "xml_framework.hpp"
using namespace xml;
using namespace xml::security;

std::string untrustedXml = getUserInput();
auto result = XmlParser::parse(untrustedXml);

if (result.isSuccess()) {
    XmlSanitizer sanitizer;
    
    // Remove potentially dangerous content
    sanitizer.setRemoveScripts(true);
    sanitizer.setRemoveEventHandlers(true);
    sanitizer.setRemoveExternalReferences(true);
    
    auto safeDoc = sanitizer.sanitize(result.value());
    // Use safeDoc safely
}
```

### Script Tag Removal

Remove `<script>` elements and similar dangerous tags:

```cpp
XmlSanitizer sanitizer;
sanitizer.setRemoveScripts(true);
```

This removes elements with names: `script`, `embed`, `object`, `applet`, `iframe`, `frame`, `frameset`

### Event Handler Removal

Remove attributes that could execute code:

```cpp
sanitizer.setRemoveEventHandlers(true);
```

This removes attributes like: `onclick`, `onload`, `onerror`, `onmouseover`, etc.

### External Reference Removal

Remove references to external resources:

```cpp
sanitizer.setRemoveExternalReferences(true);
```

This sanitizes: `href`, `src`, `action`, `data` attributes with potentially dangerous protocols.

### Whitelist Approach

For maximum security, whitelist allowed tags and attributes:

```cpp
XmlSanitizer sanitizer;

// Only allow these tags
sanitizer.setAllowedTags({"div", "span", "p", "a", "b", "i", "ul", "li"});

// Only allow these attributes
sanitizer.setAllowedAttributes({"id", "class", "href"});

auto safeDoc = sanitizer.sanitize(doc);
```

## Secure Parsing Patterns

### Pattern 1: Validate Before Processing

```cpp
auto result = XmlParser::parse(input);

if (result.isError()) {
    // Log error securely (don't expose details to users)
    logSecurityEvent("XML parse failure", result.error());
    return errorResponse("Invalid input");
}

// Validate structure
using namespace xml::validation;
XmlSchema schema;
// Define expected structure...

auto validation = schema.validate(result.value());
if (!validation.isValid()) {
    logSecurityEvent("Schema validation failure", validation.errors());
    return errorResponse("Invalid document structure");
}

// Safe to process
processDocument(result.value());
```

### Pattern 2: Sanitize User Content

```cpp
void storeUserContent(const std::string& xmlContent) {
    auto result = XmlParser::parse(xmlContent);
    
    if (result.isError()) {
        throw std::invalid_argument("Invalid XML");
    }
    
    XmlSanitizer sanitizer;
    sanitizer.setRemoveScripts(true);
    sanitizer.setRemoveEventHandlers(true);
    
    auto safeDoc = sanitizer.sanitize(result.value());
    
    // Store sanitized content
    database.store(safeDoc.serialize());
}
```

### Pattern 3: Safe Output Generation

```cpp
std::string generateOutput(const UserData& data) {
    auto elem = std::make_shared<XmlElement>("user");
    
    // setAttribute automatically escapes special characters
    elem->setAttribute("name", data.name);  // Safe!
    elem->setAttribute("email", data.email);
    
    // addText automatically escapes
    elem->addText(data.bio);  // Safe!
    
    return elem->serialize();
}
```

## Security Configuration Limits

| Limit | Default | Description |
|-------|---------|-------------|
| `MAX_DEPTH` | 1000 | Maximum element nesting depth |
| `MAX_ENTITY_EXPANSIONS` | 1000 | Maximum entity expansions |
| `MAX_ATTRIBUTE_LENGTH` | 65,536 | Maximum attribute value length |
| `MAX_TEXT_LENGTH` | 10 MB | Maximum text content length |

### Adjusting Limits

Only increase limits if absolutely necessary and you trust the input:

```cpp
// For trusted internal documents only
XmlParser::setMaxDepth(2000);
XmlParser::setMaxEntityExpansions(5000);
```

## Security Checklist

### For Untrusted Input
- [ ] Parse with default limits enabled
- [ ] Sanitize with `XmlSanitizer`
- [ ] Validate against expected schema
- [ ] Log parsing/validation failures
- [ ] Don't expose detailed error messages to users

### For File Operations
- [ ] Validate file paths
- [ ] Use absolute paths when possible
- [ ] Check file sizes before reading
- [ ] Handle I/O errors gracefully

### For Output
- [ ] Let the framework handle escaping
- [ ] Use `setAttribute()` and `addText()` methods
- [ ] Don't manually construct XML strings
- [ ] Use canonicalization for signatures

## Common Vulnerabilities and Mitigations

### 1. Cross-Site Scripting (XSS)

**Risk:** Storing and displaying unsanitized XML/HTML

**Mitigation:**
```cpp
XmlSanitizer sanitizer;
sanitizer.setRemoveScripts(true);
sanitizer.setRemoveEventHandlers(true);
sanitizer.setAllowedTags({"p", "b", "i", "a", "ul", "li"});
```

### 2. Server-Side Request Forgery (SSRF)

**Risk:** XXE attacks accessing internal resources

**Mitigation:** External entities disabled by default. Keep it that way.

### 3. Denial of Service (DoS)

**Risk:** Resource exhaustion from malicious documents

**Mitigation:**
- Keep default limits
- Set timeouts for processing
- Monitor resource usage

```cpp
// Example timeout pattern
auto future = std::async(std::launch::async, [&]() {
    return XmlParser::parse(input);
});

if (future.wait_for(std::chrono::seconds(5)) == std::future_status::timeout) {
    throw std::runtime_error("Parse timeout");
}
```

### 4. XML Injection

**Risk:** User input manipulating XML structure

**Mitigation:** Always use API methods for element creation:

```cpp
// WRONG - vulnerable to injection
std::string xml = "<user name=\"" + userName + "\"/>";

// CORRECT - safe
auto elem = std::make_shared<XmlElement>("user");
elem->setAttribute("name", userName);  // Automatically escaped
```

## Logging Security Events

```cpp
void logSecurityEvent(const std::string& event, const auto& details) {
    // Log to secure audit trail
    // Include: timestamp, event type, sanitized details, source IP
    // Don't include: full malicious payloads, sensitive data
}
```

## Security Testing

Include these tests in your security test suite:

```cpp
void testXXEPrevention() {
    std::string xxePayload = R"(
        <?xml version="1.0"?>
        <!DOCTYPE root [
            <!ENTITY xxe SYSTEM "file:///etc/passwd">
        ]>
        <root>&xxe;</root>
    )";
    
    auto result = XmlParser::parse(xxePayload);
    // Verify external entity not resolved
    if (result.isSuccess()) {
        auto text = result.value().root()->getText();
        assert(text.find("root:") == std::string::npos);
    }
}

void testBillionLaughs() {
    std::string bomb = generateBillionLaughs();
    auto result = XmlParser::parse(bomb);
    // Should fail or be limited, not hang
}

void testDeepNesting() {
    std::string deep = generateDeepNesting(10000);
    auto result = XmlParser::parse(deep);
    // Should be rejected
}
```

## Conclusion

XML Framework v3.0 provides robust security features out of the box. Follow these guidelines:

1. **Keep defaults** - Don't disable security features unless absolutely necessary
2. **Validate input** - Use schemas to validate structure
3. **Sanitize content** - Remove dangerous elements from untrusted input
4. **Use the API** - Let the framework handle escaping
5. **Monitor and log** - Track security events

---

**XML Framework v3.0 Enterprise Edition**

Copyright (c) 2025 Bennie Shearer | MIT License
