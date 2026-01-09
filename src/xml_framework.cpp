/**
 * @file xml_framework.cpp
 * @brief Implementation of W3C Object Oriented XML Framework v4.2.8
 * @author Bennie Shearer (retired)
 * @version 4.2.8
 * @date 2026-01-09
 * 
 * @copyright MIT License - Copyright (c) 2025-2026 Bennie Shearer
 */

#include "xml_framework.hpp"
#include <fstream>
#include <sstream>
#include <stack>
#include <cctype>

namespace xml {

// ============================================================================
// Enhanced XML Parser Implementation
// ============================================================================

class XmlParser {
private:
    std::string_view input_;
    size_t pos_{0};
    size_t line_{1};
    size_t column_{1};
    size_t depth_{0};
    size_t entityExpansions_{0};

public:
    explicit XmlParser(std::string_view input) : input_(input) {}

    Result<XmlDocument> parse() {
        XmlDocument doc;

        skipWhitespace();

        // Parse XML declaration if present
        if (peekString(5) == "<?xml") {
            auto declResult = parseDeclaration();
            if (!declResult) {
                return declResult.error();
            }
            auto [version, encoding, standalone] = *declResult;
            doc.setVersion(version);
            doc.setEncoding(encoding);
            doc.setStandalone(standalone);
        }

        skipWhitespace();
        
        // Parse processing instructions before root
        while (peekString(2) == "<?" && peekString(5) != "<?xml") {
            auto piResult = parseProcessingInstruction();
            if (!piResult) {
                return piResult.error();
            }
            doc.addProcessingInstruction(*piResult);
            skipWhitespace();
        }
        
        // Parse DOCTYPE if present
        if (peekString(9) == "<!DOCTYPE") {
            auto doctypeResult = parseDoctype();
            if (!doctypeResult) {
                return doctypeResult.error();
            }
            doc.setDoctype(*doctypeResult);
        }

        skipWhitespace();

        // Parse root element
        auto rootResult = parseElement();
        if (!rootResult) {
            return rootResult.error();
        }
        doc.setRoot(*rootResult);

        return doc;
    }

private:
    char peek(size_t offset = 0) const {
        if (pos_ + offset >= input_.size()) {
            return '\0';
        }
        return input_[pos_ + offset];
    }

    std::string_view peekString(size_t count) const {
        if (pos_ + count > input_.size()) {
            return "";
        }
        return input_.substr(pos_, count);
    }

    char advance() {
        if (pos_ >= input_.size()) {
            return '\0';
        }
        char c = input_[pos_++];
        if (c == '\n') {
            line_++;
            column_ = 1;
        } else {
            column_++;
        }
        return c;
    }

    void skipWhitespace() {
        while (pos_ < input_.size() && std::isspace(static_cast<unsigned char>(input_[pos_]))) {
            advance();
        }
    }
    
    std::string getContext(size_t contextSize = 50) const {
        size_t start = pos_ > contextSize ? pos_ - contextSize : 0;
        size_t end = std::min(pos_ + contextSize, input_.size());
        std::string context{input_.substr(start, end - start)};
        
        size_t markerPos = pos_ - start;
        if (markerPos < context.size()) {
            context.insert(markerPos, ">>> HERE <<<");
        }
        
        return context;
    }

    Result<std::tuple<std::string, std::string, bool>> parseDeclaration() {
        std::string version = "1.0";
        std::string encoding = "UTF-8";
        bool standalone = false;

        if (peekString(5) != "<?xml") {
            return XmlError(ErrorCode::ParseError, 
                "Expected XML declaration", line_, column_);
        }

        for (int i = 0; i < 5; i++) advance();
        skipWhitespace();

        while (peek() != '?' || peek(1) != '>') {
            if (pos_ >= input_.size()) {
                return XmlError(ErrorCode::ParseError,
                    "Unexpected end of input in XML declaration", line_, column_);
            }
            
            auto attrResult = parseAttribute();
            if (!attrResult) {
                return attrResult.error();
            }

            auto [name, value] = *attrResult;
            if (name == "version") {
                version = value;
            } else if (name == "encoding") {
                encoding = value;
            } else if (name == "standalone") {
                standalone = (value == "yes");
            }

            skipWhitespace();
        }

        if (peek() != '?' || peek(1) != '>') {
            auto err = XmlError(ErrorCode::ParseError, 
                "Expected '?>' to close XML declaration", line_, column_);
            err.context = getContext();
            return err;
        }
        advance();
        advance();

        return std::make_tuple(version, encoding, standalone);
    }
    
    Result<std::string> parseDoctype() {
        std::string doctype;
        int bracketDepth = 0;
        
        while (pos_ < input_.size()) {
            char c = peek();
            
            if (c == '[') {
                bracketDepth++;
                doctype += advance();
            } else if (c == ']') {
                bracketDepth--;
                doctype += advance();
            } else if (c == '>' && bracketDepth == 0) {
                doctype += advance();
                break;
            } else {
                doctype += advance();
            }
        }
        
        return doctype;
    }

    Result<std::pair<std::string, std::string>> parseAttribute() {
        skipWhitespace();

        std::string name;
        while (pos_ < input_.size() && 
               (std::isalnum(static_cast<unsigned char>(peek())) || 
                peek() == '_' || peek() == '-' || peek() == ':' || peek() == '.')) {
            name += advance();
        }

        if (name.empty()) {
            auto err = XmlError(ErrorCode::ParseError, 
                "Expected attribute name", line_, column_);
            err.context = getContext();
            return err;
        }

        skipWhitespace();

        if (peek() != '=') {
            auto err = XmlError(ErrorCode::ParseError, 
                "Expected '=' in attribute", line_, column_);
            err.context = getContext();
            return err;
        }
        advance();

        skipWhitespace();

        char quote = peek();
        if (quote != '"' && quote != '\'') {
            auto err = XmlError(ErrorCode::ParseError, 
                "Expected quote in attribute value", line_, column_);
            err.context = getContext();
            return err;
        }
        advance();

        std::string value;
        while (peek() != quote && peek() != '\0') {
            if (peek() == '&') {
                auto entityResult = parseEntityReference();
                if (!entityResult) {
                    return entityResult.error();
                }
                value += *entityResult;
            } else {
                value += advance();
            }
        }

        if (peek() != quote) {
            auto err = XmlError(ErrorCode::ParseError, 
                "Unclosed attribute value", line_, column_);
            err.context = getContext();
            return err;
        }
        advance();
        
        if (value.size() > config::MAX_ATTRIBUTE_LENGTH) {
            auto err = XmlError(ErrorCode::SecurityError,
                "Attribute value exceeds maximum length", line_, column_);
            return err;
        }

        return std::make_pair(name, value);
    }

    Result<std::shared_ptr<XmlElement>> parseElement() {
        skipWhitespace();
        
        if (++depth_ > config::MAX_DEPTH) {
            auto err = XmlError(ErrorCode::DepthExceeded,
                "Maximum nesting depth exceeded", line_, column_);
            err.context = getContext();
            return err;
        }

        if (peek() != '<') {
            auto err = XmlError(ErrorCode::ParseError, 
                "Expected '<' to start element", line_, column_);
            err.context = getContext();
            depth_--;
            return err;
        }
        advance();

        // Check for comments
        if (peekString(3) == "!--") {
            advance(); advance(); advance();
            while (!(peek() == '-' && peek(1) == '-' && peek(2) == '>') && peek() != '\0') {
                advance();
            }
            if (peek() == '\0') {
                auto err = XmlError(ErrorCode::ParseError, 
                    "Unclosed comment", line_, column_);
                err.context = getContext();
                depth_--;
                return err;
            }
            advance(); advance(); advance();
            depth_--;
            return parseElement();
        }

        // Parse tag name with namespace support
        std::string prefix;
        std::string localName;
        bool hasColon = false;
        
        while (pos_ < input_.size() && 
               (std::isalnum(static_cast<unsigned char>(peek())) || 
                peek() == '_' || peek() == '-' || peek() == ':' || peek() == '.')) {
            if (peek() == ':') {
                if (hasColon) {
                    auto err = XmlError(ErrorCode::MalformedTag,
                        "Multiple colons in tag name", line_, column_);
                    depth_--;
                    return err;
                }
                hasColon = true;
                prefix = localName;
                localName.clear();
                advance();
            } else {
                localName += advance();
            }
        }

        if (localName.empty()) {
            auto err = XmlError(ErrorCode::ParseError, 
                "Expected tag name", line_, column_);
            err.context = getContext();
            depth_--;
            return err;
        }

        auto element = std::make_shared<XmlElement>(localName);
        if (!prefix.empty()) {
            element->setPrefix(prefix);
        }

        skipWhitespace();

        // Parse attributes
        while (peek() != '>' && peek() != '/' && peek() != '\0') {
            auto attrResult = parseAttribute();
            if (!attrResult) {
                depth_--;
                return attrResult.error();
            }

            auto [name, value] = *attrResult;
            
            if (name == "xmlns") {
                element->setNamespace(value);
            }
            
            element->setAttribute(name, value);

            skipWhitespace();
        }

        // Check for self-closing tag
        if (peek() == '/') {
            advance();
            if (peek() != '>') {
                auto err = XmlError(ErrorCode::ParseError, 
                    "Expected '>' after '/' in self-closing tag", line_, column_);
                err.context = getContext();
                depth_--;
                return err;
            }
            advance();
            depth_--;
            return element;
        }

        if (peek() != '>') {
            auto err = XmlError(ErrorCode::ParseError, 
                "Expected '>' to close opening tag", line_, column_);
            err.context = getContext();
            depth_--;
            return err;
        }
        advance();

        // Parse children
        while (true) {
            skipWhitespace();

            if (peek() == '<' && peek(1) == '/') {
                break;
            }

            if (peek() == '<') {
                if (peekString(4) == "<!--") {
                    auto commentResult = parseComment();
                    if (!commentResult) {
                        depth_--;
                        return commentResult.error();
                    }
                    element->appendChild(*commentResult);
                } else if (peekString(9) == "<![CDATA[") {
                    auto cdataResult = parseCData();
                    if (!cdataResult) {
                        depth_--;
                        return cdataResult.error();
                    }
                    element->appendChild(*cdataResult);
                } else if (peekString(2) == "<?") {
                    auto piResult = parseProcessingInstruction();
                    if (!piResult) {
                        depth_--;
                        return piResult.error();
                    }
                    element->appendChild(*piResult);
                } else {
                    auto childResult = parseElement();
                    if (!childResult) {
                        depth_--;
                        return childResult.error();
                    }
                    element->appendChild(*childResult);
                }
            } else if (peek() != '\0') {
                auto textResult = parseText();
                if (!textResult) {
                    depth_--;
                    return textResult.error();
                }
                if (!textResult->empty()) {
                    element->appendChild(std::make_shared<XmlText>(*textResult));
                }
            } else {
                break;
            }
        }

        // Parse closing tag
        if (peek() != '<' || peek(1) != '/') {
            auto err = XmlError(ErrorCode::ParseError,
                "Expected closing tag", line_, column_);
            err.context = getContext();
            depth_--;
            return err;
        }
        
        advance(); // '<'
        advance(); // '/'

        std::string closingTag;
        while (peek() != '>' && peek() != '\0') {
            closingTag += advance();
        }

        std::string expectedClosing = localName;
        if (!prefix.empty()) {
            expectedClosing = prefix + ":" + localName;
        }

        if (closingTag != expectedClosing && closingTag != localName) {
            std::ostringstream oss;
            oss << "Mismatched closing tag: expected '" << expectedClosing 
                << "', got '" << closingTag << "'";
            auto err = XmlError(ErrorCode::ParseError, oss.str(), line_, column_);
            err.context = getContext();
            depth_--;
            return err;
        }

        if (peek() != '>') {
            auto err = XmlError(ErrorCode::ParseError, 
                "Expected '>' to close closing tag", line_, column_);
            err.context = getContext();
            depth_--;
            return err;
        }
        advance();

        depth_--;
        return element;
    }

    Result<std::string> parseText() {
        std::string text;
        while (peek() != '<' && peek() != '\0') {
            if (peek() == '&') {
                auto entityResult = parseEntityReference();
                if (!entityResult) {
                    return entityResult.error();
                }
                text += *entityResult;
            } else {
                text += advance();
            }
        }

        text = trim(text);
        
        if (text.size() > config::MAX_TEXT_LENGTH) {
            return XmlError(ErrorCode::SecurityError,
                "Text content exceeds maximum length", line_, column_);
        }

        return text;
    }
    
    Result<std::string> parseEntityReference() {
        if (++entityExpansions_ > config::MAX_ENTITY_EXPANSIONS) {
            return XmlError(ErrorCode::EntityExpansion,
                "Too many entity expansions (possible billion laughs attack)",
                line_, column_);
        }
        
        if (peek() != '&') {
            return std::string(1, advance());
        }
        
        advance(); // skip &
        
        std::string entity;
        while (peek() != ';' && peek() != '\0' && entity.size() < 20) {
            entity += advance();
        }
        
        if (peek() != ';') {
            return XmlError(ErrorCode::ParseError,
                "Unclosed entity reference", line_, column_);
        }
        advance(); // skip ;
        
        // Handle numeric entities
        if (!entity.empty() && entity[0] == '#') {
            int code = 0;
            try {
                if (entity.size() > 1 && (entity[1] == 'x' || entity[1] == 'X')) {
                    code = std::stoi(entity.substr(2), nullptr, 16);
                } else {
                    code = std::stoi(entity.substr(1));
                }
                if (code < 0 || code > 0x10FFFF) {
                    return XmlError(ErrorCode::InvalidEncoding,
                        "Invalid character code in entity", line_, column_);
                }
                
                // Handle UTF-8 encoding for Unicode code points
                if (code < 0x80) {
                    return std::string(1, static_cast<char>(code));
                } else if (code < 0x800) {
                    std::string result;
                    result += static_cast<char>(0xC0 | (code >> 6));
                    result += static_cast<char>(0x80 | (code & 0x3F));
                    return result;
                } else if (code < 0x10000) {
                    std::string result;
                    result += static_cast<char>(0xE0 | (code >> 12));
                    result += static_cast<char>(0x80 | ((code >> 6) & 0x3F));
                    result += static_cast<char>(0x80 | (code & 0x3F));
                    return result;
                } else {
                    std::string result;
                    result += static_cast<char>(0xF0 | (code >> 18));
                    result += static_cast<char>(0x80 | ((code >> 12) & 0x3F));
                    result += static_cast<char>(0x80 | ((code >> 6) & 0x3F));
                    result += static_cast<char>(0x80 | (code & 0x3F));
                    return result;
                }
            } catch (...) {
                return XmlError(ErrorCode::ParseError,
                    "Invalid numeric entity", line_, column_);
            }
        }
        
        // Handle named entities
        if (entity == "amp") return std::string("&");
        if (entity == "lt") return std::string("<");
        if (entity == "gt") return std::string(">");
        if (entity == "quot") return std::string("\"");
        if (entity == "apos") return std::string("'");
        if (entity == "nbsp") return std::string(" ");
        
        // Unknown entity - return as-is
        return std::string("&") + entity + ";";
    }

    Result<std::shared_ptr<XmlComment>> parseComment() {
        if (peekString(4) != "<!--") {
            auto err = XmlError(ErrorCode::ParseError, 
                "Expected '<!--' to start comment", line_, column_);
            err.context = getContext();
            return err;
        }

        advance(); advance(); advance(); advance(); // Skip "<!--"

        std::string comment;
        while (!(peek() == '-' && peek(1) == '-' && peek(2) == '>') && peek() != '\0') {
            comment += advance();
        }

        if (peek() == '\0') {
            auto err = XmlError(ErrorCode::ParseError, 
                "Unclosed comment", line_, column_);
            err.context = getContext();
            return err;
        }

        advance(); advance(); advance(); // Skip "-->"

        return std::make_shared<XmlComment>(comment);
    }
    
    Result<std::shared_ptr<XmlCData>> parseCData() {
        if (peekString(9) != "<![CDATA[") {
            auto err = XmlError(ErrorCode::ParseError,
                "Expected '<![CDATA[' to start CDATA section", line_, column_);
            err.context = getContext();
            return err;
        }
        
        for (int i = 0; i < 9; i++) advance();
        
        std::string content;
        while (!(peek() == ']' && peek(1) == ']' && peek(2) == '>') && peek() != '\0') {
            content += advance();
        }
        
        if (peek() == '\0') {
            auto err = XmlError(ErrorCode::ParseError,
                "Unclosed CDATA section", line_, column_);
            err.context = getContext();
            return err;
        }
        
        advance(); advance(); advance(); // Skip "]]>"
        
        return std::make_shared<XmlCData>(content);
    }
    
    Result<std::shared_ptr<XmlProcessingInstruction>> parseProcessingInstruction() {
        if (peek() != '<' || peek(1) != '?') {
            auto err = XmlError(ErrorCode::ParseError,
                "Expected '<?' to start processing instruction", line_, column_);
            err.context = getContext();
            return err;
        }
        
        advance(); advance(); // Skip "<?"
        
        std::string target;
        while (peek() != ' ' && peek() != '?' && peek() != '\0' &&
               !std::isspace(static_cast<unsigned char>(peek()))) {
            target += advance();
        }
        
        if (target.empty()) {
            auto err = XmlError(ErrorCode::ParseError,
                "Expected target in processing instruction", line_, column_);
            err.context = getContext();
            return err;
        }
        
        skipWhitespace();
        
        std::string data;
        while (!(peek() == '?' && peek(1) == '>') && peek() != '\0') {
            data += advance();
        }
        
        if (peek() == '\0') {
            auto err = XmlError(ErrorCode::ParseError,
                "Unclosed processing instruction", line_, column_);
            err.context = getContext();
            return err;
        }
        
        advance(); advance(); // Skip "?>"
        
        return std::make_shared<XmlProcessingInstruction>(target, trim(data));
    }
};

// ============================================================================
// XmlDocument Implementation
// ============================================================================

Result<XmlDocument> XmlDocument::loadFromFile(const std::string& filename) {
    std::ifstream file(filename, std::ios::binary);
    if (!file.is_open()) {
        return XmlError(ErrorCode::FileNotFound, "Cannot open file: " + filename);
    }

    std::stringstream buffer;
    buffer << file.rdbuf();
    std::string content = buffer.str();
    
    // Remove BOM if present
    content = EncodingDetector::removeBOM(content);

    return parse(content);
}

Result<XmlDocument> XmlDocument::parse(const std::string& xmlContent) {
    // Remove BOM if present
    std::string content = EncodingDetector::removeBOM(xmlContent);
    
    XmlParser parser(content);
    return parser.parse();
}

} // namespace xml
