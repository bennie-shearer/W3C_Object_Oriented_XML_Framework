# W3C Object Oriented XML Framework - XPath Guide
Version 4.2.8

**Complete Guide to XPath Queries**

## Overview

XML Framework v3.0 includes an enhanced XPath engine supporting a subset of XPath 1.0 syntax for querying XML documents.

## Basic Queries

### Absolute Paths

Start from the document root with `/`:

```cpp
auto& doc = result.value();

// Direct path to elements
auto items = doc.query("/root/items/item");

// Path to deeply nested element
auto value = doc.query("/config/database/connection/host");
```

### Relative Paths

Query from current context:

```cpp
// From root element
auto children = doc.root()->query("child/grandchild");
```

### Wildcard Selection

Use `*` to match any element:

```cpp
// All direct children of items
auto all = doc.query("/root/items/*");

// All children named anything under data
auto data = doc.query("/root/data/*");
```

## Predicates

### Attribute Predicates

Filter by attribute values:

```cpp
// Elements with specific attribute value
auto books = doc.query("/library/book[@category='fiction']");

// Elements with specific id
auto item = doc.query("/catalog/item[@id='123']");

// Numeric comparison
auto expensive = doc.query("/store/product[@price>'100']");
```

### Attribute Existence

Check if attribute exists:

```cpp
// Elements that have the 'active' attribute
auto active = doc.query("/users/user[@active]");
```

### Position Predicates

Select by position (1-indexed):

```cpp
// First item
auto first = doc.query("/root/items/item[1]");

// Second item
auto second = doc.query("/root/items/item[2]");

// Last item (using last() function - if supported)
// Note: Basic implementation may use findAll + manual last
```

## Axes

### Child Axis (default)

```cpp
// These are equivalent
auto items1 = doc.query("/root/child::items");
auto items2 = doc.query("/root/items");
```

### Descendant Axis

Use `//` for descendants at any depth:

```cpp
// All 'item' elements anywhere in document
auto allItems = doc.query("//item");

// All items under a specific parent
auto nestedItems = doc.query("/root//item");
```

### Descendant-or-Self Axis

```cpp
// Current node and all descendants
auto all = doc.query("/root/descendant-or-self::*");
```

### Parent Axis

```cpp
// Not directly supported in query syntax
// Use programmatic access:
auto child = doc.query("/root/items/item[1]");
if (!child.empty()) {
    auto parent = child[0]->parent().lock();
}
```

## Predicate Operators

### Comparison Operators

| Operator | Syntax | Example |
|----------|--------|---------|
| Equals | `=` | `[@id='1']` |
| Not Equals | `!=` | `[@status!='deleted']` |
| Less Than | `<` | `[@price<'50']` |
| Greater Than | `>` | `[@count>'10']` |
| Less or Equal | `<=` | `[@qty<='100']` |
| Greater or Equal | `>=` | `[@age>='18']` |

### String Functions

```cpp
// Contains
auto matches = doc.query("/items/item[contains(@name,'test')]");

// Starts-with
auto starts = doc.query("/items/item[starts-with(@code,'A')]");

// Ends-with (extension)
auto ends = doc.query("/items/item[ends-with(@file,'.xml')]");
```

## Complex Queries

### Combining Predicates

```cpp
// Multiple conditions (implicit AND)
auto filtered = doc.query("/products/product[@category='electronics'][@inStock='true']");

// Alternative: chain predicates
auto result = doc.query("/products/product[@price>'100'][@rating>'4']");
```

### Nested Paths with Predicates

```cpp
// Find items in specific categories
auto items = doc.query("/store/categories/category[@name='books']/item");

// Find users with specific roles
auto admins = doc.query("/system/users/user[@role='admin']/permissions");
```

## Performance Tips

### 1. Be Specific

More specific paths are faster:

```cpp
// Slower - searches entire document
auto slow = doc.query("//item[@id='1']");

// Faster - direct path
auto fast = doc.query("/root/items/item[@id='1']");
```

### 2. Use Early Termination

If you only need the first match:

```cpp
auto results = doc.query("/data//item[@status='active']");
if (!results.empty()) {
    auto first = results[0];
    // Use first, ignore rest
}
```

### 3. Cache Repeated Queries

```cpp
// Cache results for repeated access
auto allItems = doc.query("/catalog/items/item");

for (const auto& item : allItems) {
    // Process each item
}
```

### 4. Use Programmatic Access When Appropriate

Sometimes direct access is cleaner:

```cpp
// Instead of:
auto result = doc.query("/root/config/setting[@name='timeout']");

// Consider:
auto config = doc.root()->getChild("config");
if (config) {
    for (auto& setting : config->findAll("setting")) {
        if (setting->attribute("name") == "timeout") {
            // Found it
        }
    }
}
```

## Examples

### Example 1: Process All Books

```cpp
std::string xml = R"(
<library>
    <book category="fiction" isbn="123">
        <title>The Great Novel</title>
        <author>John Doe</author>
        <price>19.99</price>
    </book>
    <book category="non-fiction" isbn="456">
        <title>Learn C++</title>
        <author>Jane Smith</author>
        <price>49.99</price>
    </book>
</library>
)";

auto result = XmlParser::parse(xml);
auto& doc = result.value();

// All books
auto books = doc.query("/library/book");
std::cout << "Total books: " << books.size() << "\n";

// Fiction books
auto fiction = doc.query("/library/book[@category='fiction']");
for (auto& book : fiction) {
    auto title = book->getChild("title");
    std::cout << "Fiction: " << title->getText() << "\n";
}
```

### Example 2: Find Configuration Values

```cpp
std::string xml = R"(
<config>
    <database>
        <host>localhost</host>
        <port>5432</port>
        <credentials>
            <username>admin</username>
            <password>secret</password>
        </credentials>
    </database>
    <features>
        <feature name="cache" enabled="true"/>
        <feature name="logging" enabled="true" level="debug"/>
        <feature name="metrics" enabled="false"/>
    </features>
</config>
)";

auto result = XmlParser::parse(xml);
auto& doc = result.value();

// Get database host
auto hosts = doc.query("/config/database/host");
if (!hosts.empty()) {
    std::cout << "Host: " << hosts[0]->getText() << "\n";
}

// Get all enabled features
auto enabled = doc.query("/config/features/feature[@enabled='true']");
for (auto& feature : enabled) {
    std::cout << "Enabled: " << feature->attribute("name") << "\n";
}
```

### Example 3: Process Order Items

```cpp
std::string xml = R"(
<order id="12345">
    <customer>John Doe</customer>
    <items>
        <item sku="A001" qty="2" price="10.00">Widget</item>
        <item sku="B002" qty="1" price="25.00">Gadget</item>
        <item sku="C003" qty="3" price="5.00">Thingy</item>
    </items>
    <shipping>
        <method>Express</method>
        <address>123 Main St</address>
    </shipping>
</order>
)";

auto result = XmlParser::parse(xml);
auto& doc = result.value();

// Get all items
auto items = doc.query("/order/items/item");

double total = 0;
for (auto& item : items) {
    int qty = std::stoi(item->attribute("qty"));
    double price = std::stod(item->attribute("price"));
    total += qty * price;
    
    std::cout << item->getText() << ": " 
              << qty << " x $" << price << "\n";
}

std::cout << "Total: $" << total << "\n";
```

## XPath Engine Direct Access

For advanced usage, access the XPath engine directly:

```cpp
using namespace xml::xpath;

XPathEngine engine;

// Evaluate against document
auto results = engine.evaluate(doc, "/root/items/item[@status='active']");

// Evaluate against specific element
auto element = doc.root()->getChild("items");
auto subResults = engine.evaluate(element, "item[@price>'20']");
```

## Limitations

The current XPath implementation supports:
- Child axis (`/`)
- Descendant axis (`//`)
- Attribute predicates (`[@attr='value']`)
- Position predicates (`[1]`, `[2]`)
- Basic comparison operators
- String functions: contains, starts-with, ends-with

Not currently supported:
- Union operator (`|`)
- Arithmetic expressions
- Following/preceding sibling axes in query syntax
- Full XPath 2.0/3.0 features

## Troubleshooting

### Query Returns Empty

1. Check path is correct
2. Verify element names match exactly (case-sensitive)
3. Check attribute values match exactly
4. Use `serializePretty()` to inspect document structure

### Unexpected Results

1. Print all matches to verify
2. Check for whitespace in values
3. Verify predicate syntax

```cpp
auto results = doc.query("/path/to/element");
std::cout << "Found " << results.size() << " matches:\n";
for (auto& elem : results) {
    std::cout << "  - " << elem->serialize() << "\n";
}
```

---

**XML Framework v3.0 Enterprise Edition**

Copyright (c) 2025 Bennie Shearer | MIT License
