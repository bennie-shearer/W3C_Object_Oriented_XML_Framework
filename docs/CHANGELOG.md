# W3C Object Oriented XML Framework - Change Log
Version 4.2.8

All notable changes to W3C Object Oriented XML Framework will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.0.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [4.2.8] - 2026-01-09

### Changed

- Version increment to 4.2.8
- All version references updated consistently
- Verified no Unicode characters present (ASCII-safe)

## [4.2.7] - 2026-01-09

### Added

- **XmlElement Sibling Navigation**
  - `getNextSibling()`: Get next sibling element
  - `getPreviousSibling()`: Get previous sibling element
  - `getSiblingIndex()`: Get index among siblings
  - `isFirstChild()`: Check if element is first child
  - `isLastChild()`: Check if element is last child

- **XmlElement Creation Utilities**
  - `createChild(tag)`: Create and append child element
  - `createChild(tag, text)`: Create child with text content
  - `createChild(tag, attrs)`: Create child with attributes

- **XmlElement Text Utilities**
  - `hasTextContent()`: Check if element has any text content
  - `hasText(text)`: Check for specific text content
  - `getTrimmedText()`: Get whitespace-trimmed text
  - `getTextNodes()`: Get all text node children

- **XmlElement Attribute Utilities**
  - `getAttributeList()`: Get attributes as vector of pairs
  - `setAttributeList()`: Set multiple attributes from vector
  - `copyAttributesFrom()`: Copy attributes from another element

- **XmlElement Comparison**
  - `structurallyEquals()`: Check structural equality

### Fixed

- Replaced all Unicode characters with ASCII-safe alternatives
- Fixed project name in CMakeLists.txt (hyphens to underscores)

## [4.2.6] - 2026-01-09

### Added

- **XmlElement Enhancements**
  - `getPath()`: Get XPath-style path to element from root
  - `getChildText()`: Get text content of named child element
  - `getChildTextOr()`: Get child text with default value
  - `hasChildElements()`: Check if element has child elements
  - `countChildrenByTag()`: Count children matching a tag name
  - `countIf()`: Count children matching a predicate
  - `removeAllChildrenByTag()`: Batch remove children by tag name
  - `swapChildren()`: Swap two children by index
  - `sortChildrenByTag()`: Sort child elements alphabetically by tag
  - `getAttributeAsInt()`: Parse attribute as integer
  - `getAttributeAsDouble()`: Parse attribute as double
  - `getAttributeAsBool()`: Parse attribute as boolean
  - `childElementCount()`: Count only element children
  - `getChildElements()`: Get vector of child elements only

- **XmlDocument Enhancements**
  - `isEmpty()`: Check if document is empty
  - `clear()`: Clear document and reset to defaults
  - `getElementCount()`: Get total element count
  - `getTotalNodeCount()`: Get total node count
  - `getMaxDepth()`: Get maximum nesting depth
  - `getElementByPath()`: Find element by simplified XPath
  - `containsElement()`: Check if document contains element

### Fixed

- Fixed header comment version inconsistency
- Fixed XmlError::severityToString() missing Debug case

## [4.2.5] - 2026-01-03

### Fixed

- Fixed compiler warning with static_cast for portable duration output

## [4.0.0] - 2026-01-01

### Added

- Complete XML 1.0 specification support
- Full namespace handling
- CDATA, comments, and processing instructions
- Entity expansion (predefined and numeric)
- Builder pattern for document construction
- XPath query engine with predicates
- Streaming SAX-style parser
- XML validation framework
- Pretty printing and minification
- Base64 encoding/decoding
- Simple cryptographic utilities
- Document comparison and diff

### Changed

- Modernized to C++20 standard
- Zero external dependencies
- Header-only library option
- Cross-platform support (Windows, Linux, macOS)
