/**
 * @file xml_framework.hpp
 * @brief W3C Object Oriented XML Framework v4.2.8 - Production Enterprise Edition
 * @author Bennie Shearer (retired)
 * @version 4.2.8
 * @date 2026-01-09
 * 
 * A comprehensive, production-grade XML framework with:
 * - Full XML 1.0 support (CDATA, PI, Namespaces, Entities)
 * - SAX-style streaming parser for large files
 * - XPath-like query engine with functions
 * - Schema validation framework
 * - Document merging and diffing
 * - XSLT-like transformations
 * - XML Canonicalization (C14N)
 * - Bidirectional JSON conversion
 * - Thread-safety options
 * - Performance optimizations
 * - Security hardening
 * - Document statistics and metrics
 * - Built-in benchmarking utilities
 * 
 * v4.0.0 Enhancements:
 * - XML Encryption utilities (Base64, XOR cipher)
 * - Document hashing and digital signatures
 * - XInclude-style external file inclusion
 * - Lazy/deferred parsing for large documents
 * - Advanced XML formatting and beautification
 * - Full element path tracking (XPath-style)
 * - Batch document processing
 * - Custom validation callbacks
 * - Whitespace handling modes
 * - Document normalization utilities
 * - Range-based element iteration
 * - XML catalog for URI resolution
 * - Enhanced statistics and profiling
 * - Document Event System (observer pattern)
 * - Undo/Redo support (command pattern)
 * - Async parsing with progress callbacks
 * - XML fragment parsing
 * - Streaming XML writer
 * - Document cloning
 * - XML template engine
 * - XML comparison utilities
 * - Document snapshots
 * - Memory usage tracking
 * - XPath axis support
 * - Enhanced namespace management
 * 
 * v4.2.8 Enhancements:
 * - Comprehensive test suite (75+ tests)
 * - Performance benchmark infrastructure
 * - Version consistency fixes
 * - Enhanced documentation
 * 
 * v4.2.8 Enhancements:
 * - Fixed header comment version inconsistency
 * - Added getPath() method for XPath-style element paths
 * - Added getChildText() convenience method
 * - Added hasChildElements() method
 * - Added countChildrenByTag() method
 * - Added removeAllChildrenByTag() method
 * - Added swapChildren() method
 * - Added sortChildrenByTag() method
 * - Added attribute type conversion methods (asInt, asDouble, asBool)
 * - Added XmlDocument::isEmpty() and clear() methods
 * - Added getElementCount() to XmlDocument
 * - Enhanced test suite with new feature tests
 * 
 * @copyright MIT License - Copyright (c) 2025-2026 Bennie Shearer
 */

#ifndef XML_FRAMEWORK_HPP
#define XML_FRAMEWORK_HPP

#include <string>
#include <string_view>
#include <vector>
#include <memory>
#include <map>
#include <unordered_map>
#include <unordered_set>
#include <optional>
#include <concepts>
#include <ranges>
#include <algorithm>
#include <sstream>
#include <fstream>
#include <stdexcept>
#include <cctype>
#include <functional>
#include <chrono>
#include <mutex>
#include <shared_mutex>
#include <future>
#include <set>
#include <variant>
#include <stack>
#include <queue>
#include <deque>
#include <numeric>
#include <cstring>
#include <iomanip>
#include <atomic>
#include <cstdint>
#include <cmath>
#include <limits>

// Platform detection
#if defined(_WIN32) || defined(_WIN64)
    #define XML_PLATFORM_WINDOWS 1
#elif defined(__APPLE__) && defined(__MACH__)
    #define XML_PLATFORM_MACOS 1
#elif defined(__linux__)
    #define XML_PLATFORM_LINUX 1
#else
    #define XML_PLATFORM_UNKNOWN 1
#endif

namespace xml {

// ============================================================================
// Version Information
// ============================================================================

namespace version {
    constexpr int MAJOR = 4;
    constexpr int MINOR = 2;
    constexpr int PATCH = 8;
    constexpr const char* STRING = "4.2.8";
    constexpr const char* NAME = "W3C Object Oriented XML Framework";
    constexpr const char* DATE = "2026-01-09";
    constexpr const char* AUTHOR = "Bennie Shearer";
    
    [[nodiscard]] inline std::string getFullVersion() {
        return std::string(NAME) + " v" + STRING;
    }
    
    [[nodiscard]] inline std::string getBuildInfo() {
        std::ostringstream oss;
        oss << "XML Framework v" << STRING << " (" << DATE << ")\n";
        oss << "Author: " << AUTHOR << "\n";
        oss << "Platform: ";
        #if defined(XML_PLATFORM_WINDOWS)
            oss << "Windows";
        #elif defined(XML_PLATFORM_MACOS)
            oss << "macOS";
        #elif defined(XML_PLATFORM_LINUX)
            oss << "Linux";
        #else
            oss << "Unknown";
        #endif
        return oss.str();
    }
    
    [[nodiscard]] constexpr bool isCompatible(int major, int minor, int patch = 0) {
        if (major != MAJOR) return false;
        if (minor > MINOR) return false;
        if (minor == MINOR && patch > PATCH) return false;
        return true;
    }
}

// ============================================================================
// Configuration Constants
// ============================================================================

namespace config {
    constexpr size_t MAX_DEPTH = 1000;              // Max nesting depth
    constexpr size_t MAX_ATTRIBUTE_LENGTH = 65536;  // Max attribute value length
    constexpr size_t MAX_TEXT_LENGTH = 10485760;    // Max text node length (10MB)
    constexpr size_t MAX_ENTITY_EXPANSIONS = 1000;  // Prevent billion laughs
    constexpr size_t DEFAULT_BUFFER_SIZE = 8192;    // Streaming buffer size
    constexpr size_t MAX_TAG_LENGTH = 4096;         // Max tag name length
    constexpr bool ENABLE_XXE_PROTECTION = true;    // Disable external entities
    constexpr bool ENABLE_VALIDATION = true;        // Enable validation
    constexpr size_t STRING_POOL_THRESHOLD = 100;   // Min strings for pooling
    constexpr size_t OBJECT_POOL_SIZE = 1024;       // Object pool size (v4.0.0)
    constexpr size_t CHUNK_SIZE = 65536;            // Streaming chunk size (v4.0.0)
    constexpr uint32_t BINARY_MAGIC = 0x584D4C42;   // "XMLB" magic number (v4.0.0)
    constexpr uint16_t BINARY_VERSION = 1;          // Binary format version (v4.0.0)
    constexpr size_t MAX_UNDO_HISTORY = 100;        // Max undo operations (v4.0.0)
    constexpr size_t INTERN_THRESHOLD = 8;          // Min string length for interning (v4.0.0)
}

// ============================================================================
// Error Handling - Enhanced
// ============================================================================

enum class ErrorCode {
    Success = 0,
    ParseError,
    InvalidXML,
    FileNotFound,
    FileIOError,
    InvalidEncoding,
    MalformedTag,
    MissingAttribute,
    InvalidOperation,
    DepthExceeded,
    EntityExpansion,
    ValidationError,
    QueryError,
    ThreadingError,
    SecurityError,
    TransformError,
    MergeConflict,
    SchemaError,
    EncodingError,
    StreamError,
    BinaryFormatError,   // v4.0.0
    VersionMismatch,     // v4.0.0
    MemoryError,         // v4.0.0
    TimeoutError,        // v4.0.0
    CancellationError    // v4.0.0
};

enum class Severity {
    Debug,    // v4.0.0
    Info,
    Warning,
    Error,
    Fatal
};

// v4.0.0: Parse mode for error recovery
enum class ParseMode {
    Strict,     // Fail on any error
    Lenient,    // Try to recover from minor errors
    BestEffort  // Parse as much as possible
};

[[nodiscard]] inline std::string_view errorCodeToString(ErrorCode code) {
    switch (code) {
        case ErrorCode::Success: return "Success";
        case ErrorCode::ParseError: return "Parse Error";
        case ErrorCode::InvalidXML: return "Invalid XML";
        case ErrorCode::FileNotFound: return "File Not Found";
        case ErrorCode::FileIOError: return "File I/O Error";
        case ErrorCode::InvalidEncoding: return "Invalid Encoding";
        case ErrorCode::MalformedTag: return "Malformed Tag";
        case ErrorCode::MissingAttribute: return "Missing Attribute";
        case ErrorCode::InvalidOperation: return "Invalid Operation";
        case ErrorCode::DepthExceeded: return "Depth Exceeded";
        case ErrorCode::EntityExpansion: return "Entity Expansion Attack";
        case ErrorCode::ValidationError: return "Validation Error";
        case ErrorCode::QueryError: return "Query Error";
        case ErrorCode::ThreadingError: return "Threading Error";
        case ErrorCode::SecurityError: return "Security Error";
        case ErrorCode::TransformError: return "Transform Error";
        case ErrorCode::MergeConflict: return "Merge Conflict";
        case ErrorCode::SchemaError: return "Schema Error";
        case ErrorCode::EncodingError: return "Encoding Error";
        case ErrorCode::StreamError: return "Stream Error";
        case ErrorCode::BinaryFormatError: return "Binary Format Error";
        case ErrorCode::VersionMismatch: return "Version Mismatch";
        case ErrorCode::MemoryError: return "Memory Error";
        case ErrorCode::TimeoutError: return "Timeout Error";
        case ErrorCode::CancellationError: return "Cancellation Error";
        default: return "Unknown Error";
    }
}

[[nodiscard]] inline std::string_view severityToString(Severity sev) {
    switch (sev) {
        case Severity::Debug:   return "DEBUG";
        case Severity::Info:    return "INFO";
        case Severity::Warning: return "WARNING";
        case Severity::Error:   return "ERROR";
        case Severity::Fatal:   return "FATAL";
        default:                return "UNKNOWN";
    }
}

class XmlError {
public:
    ErrorCode code;
    Severity severity{Severity::Error};
    std::string message;
    size_t line{0};
    size_t column{0};
    std::string context;
    std::vector<std::string> stackTrace;
    std::chrono::system_clock::time_point timestamp;
    
    XmlError(ErrorCode c, std::string msg, size_t ln = 0, size_t col = 0)
        : code(c), message(std::move(msg)), line(ln), column(col),
          timestamp(std::chrono::system_clock::now()) {}
    
    XmlError(ErrorCode c, Severity sev, std::string msg, size_t ln = 0, size_t col = 0)
        : code(c), severity(sev), message(std::move(msg)), line(ln), column(col),
          timestamp(std::chrono::system_clock::now()) {}
    
    [[nodiscard]] std::string what() const {
        std::ostringstream oss;
        oss << "[" << severityToString() << "] ";
        oss << errorCodeToString(code) << ": " << message;
        
        if (line > 0) {
            oss << " at line " << line << ", column " << column;
        }
        
        if (!context.empty()) {
            oss << "\nContext: " << context;
        }
        
        if (!stackTrace.empty()) {
            oss << "\nStack trace:";
            for (const auto& trace : stackTrace) {
                oss << "\n  " << trace;
            }
        }
        
        return oss.str();
    }
    
    void addStackTrace(const std::string& trace) {
        stackTrace.push_back(trace);
    }
    
    [[nodiscard]] std::string getTimestamp() const {
        auto time_t = std::chrono::system_clock::to_time_t(timestamp);
        std::ostringstream oss;
        oss << std::put_time(std::localtime(&time_t), "%Y-%m-%d %H:%M:%S");
        return oss.str();
    }
    
private:
    [[nodiscard]] std::string_view severityToString() const {
        switch (severity) {
            case Severity::Debug:   return "DEBUG";
            case Severity::Info:    return "INFO";
            case Severity::Warning: return "WARNING";
            case Severity::Error:   return "ERROR";
            case Severity::Fatal:   return "FATAL";
            default:                return "UNKNOWN";
        }
    }
};

// v4.0.0: Error collection for batch processing
class ErrorCollection {
private:
    std::vector<XmlError> errors_;
    mutable std::mutex mutex_;
    size_t maxErrors_{100};
    
public:
    void add(XmlError error) {
        std::lock_guard<std::mutex> lock(mutex_);
        if (errors_.size() < maxErrors_) {
            errors_.push_back(std::move(error));
        }
    }
    
    void clear() {
        std::lock_guard<std::mutex> lock(mutex_);
        errors_.clear();
    }
    
    [[nodiscard]] bool hasErrors() const {
        std::lock_guard<std::mutex> lock(mutex_);
        return !errors_.empty();
    }
    
    [[nodiscard]] bool hasFatalErrors() const {
        std::lock_guard<std::mutex> lock(mutex_);
        return std::any_of(errors_.begin(), errors_.end(),
            [](const XmlError& e) { return e.severity == Severity::Fatal; });
    }
    
    [[nodiscard]] size_t count() const {
        std::lock_guard<std::mutex> lock(mutex_);
        return errors_.size();
    }
    
    [[nodiscard]] std::vector<XmlError> getErrors() const {
        std::lock_guard<std::mutex> lock(mutex_);
        return errors_;
    }
    
    [[nodiscard]] std::string getSummary() const {
        std::lock_guard<std::mutex> lock(mutex_);
        std::ostringstream oss;
        oss << "Error Summary: " << errors_.size() << " total\n";
        oss << "  Fatal: " << std::count_if(errors_.begin(), errors_.end(),
            [](const XmlError& e) { return e.severity == Severity::Fatal; }) << "\n";
        oss << "  Error: " << std::count_if(errors_.begin(), errors_.end(),
            [](const XmlError& e) { return e.severity == Severity::Error; }) << "\n";
        oss << "  Warning: " << std::count_if(errors_.begin(), errors_.end(),
            [](const XmlError& e) { return e.severity == Severity::Warning; }) << "\n";
        return oss.str();
    }
    
    void setMaxErrors(size_t max) { maxErrors_ = max; }
};

// ============================================================================
// Result Type - Enhanced with Monadic Operations
// ============================================================================

template<typename T>
class Result {
private:
    std::optional<T> value_;
    std::optional<XmlError> error_;
    
public:
    Result(T&& val) : value_(std::move(val)) {}
    Result(const T& val) : value_(val) {}
    Result(XmlError&& err) : error_(std::move(err)) {}
    Result(const XmlError& err) : error_(err) {}
    
    [[nodiscard]] bool has_value() const noexcept { return value_.has_value(); }
    [[nodiscard]] bool has_error() const noexcept { return error_.has_value(); }
    [[nodiscard]] bool isSuccess() const noexcept { return has_value(); }  // Alias
    [[nodiscard]] bool isError() const noexcept { return has_error(); }     // Alias
    [[nodiscard]] explicit operator bool() const noexcept { return has_value(); }
    
    [[nodiscard]] T& value() {
        if (!value_) throw std::runtime_error("Accessing value of failed Result");
        return *value_;
    }
    
    [[nodiscard]] const T& value() const {
        if (!value_) throw std::runtime_error("Accessing value of failed Result");
        return *value_;
    }
    
    [[nodiscard]] T& operator*() { return value(); }
    [[nodiscard]] const T& operator*() const { return value(); }
    [[nodiscard]] T* operator->() { return &value(); }
    [[nodiscard]] const T* operator->() const { return &value(); }
    
    [[nodiscard]] XmlError& error() {
        if (!error_) throw std::runtime_error("Accessing error of successful Result");
        return *error_;
    }
    
    [[nodiscard]] const XmlError& error() const {
        if (!error_) throw std::runtime_error("Accessing error of successful Result");
        return *error_;
    }
    
    // Monadic operations
    template<typename F>
    auto map(F&& func) -> Result<decltype(func(std::declval<T>()))> {
        using U = decltype(func(std::declval<T>()));
        if (has_value()) {
            return Result<U>(func(*value_));
        }
        return Result<U>(*error_);
    }
    
    template<typename F>
    auto flatMap(F&& func) -> decltype(func(std::declval<T>())) {
        if (has_value()) {
            return func(*value_);
        }
        using ReturnType = decltype(func(std::declval<T>()));
        return ReturnType(*error_);
    }
    
    [[nodiscard]] T value_or(T&& default_value) const {
        return has_value() ? *value_ : std::forward<T>(default_value);
    }
    
    template<typename F>
    Result<T>& onSuccess(F&& func) {
        if (has_value()) {
            func(*value_);
        }
        return *this;
    }
    
    template<typename F>
    Result<T>& onError(F&& func) {
        if (has_error()) {
            func(*error_);
        }
        return *this;
    }
};

template<>
class Result<void> {
private:
    std::optional<XmlError> error_;
    
public:
    Result() = default;
    Result(XmlError&& err) : error_(std::move(err)) {}
    Result(const XmlError& err) : error_(err) {}
    
    [[nodiscard]] bool has_value() const noexcept { return !error_.has_value(); }
    [[nodiscard]] bool has_error() const noexcept { return error_.has_value(); }
    [[nodiscard]] bool isSuccess() const noexcept { return has_value(); }  // Alias
    [[nodiscard]] bool isError() const noexcept { return has_error(); }     // Alias
    [[nodiscard]] explicit operator bool() const noexcept { return has_value(); }
    
    [[nodiscard]] XmlError& error() {
        if (!error_) throw std::runtime_error("Accessing error of successful Result");
        return *error_;
    }
    
    [[nodiscard]] const XmlError& error() const {
        if (!error_) throw std::runtime_error("Accessing error of successful Result");
        return *error_;
    }
};

// ============================================================================
// Concepts
// ============================================================================

template<typename T>
concept StringLike = std::convertible_to<T, std::string_view>;

template<typename T>
concept XmlSerializable = requires(const T& t) {
    { t.toXmlString() } -> std::convertible_to<std::string>;
};

template<typename F, typename T>
concept Predicate = requires(F f, const T& t) {
    { f(t) } -> std::convertible_to<bool>;
};

template<typename F, typename T>
concept Transformer = requires(F f, T& t) {
    { f(t) } -> std::same_as<void>;
};

template<typename F>
concept ElementVisitor = requires(F f, const std::string& tag, const std::map<std::string, std::string>& attrs) {
    { f(tag, attrs) } -> std::same_as<void>;
};

// ============================================================================
// Forward Declarations
// ============================================================================

class XmlElement;
class XmlDocument;
class XmlNode;
class XmlBuilder;
class XmlStreamParser;
class XmlValidator;
class XmlTransformer;

// ============================================================================
// XML Utility Functions - Enhanced
// ============================================================================

inline std::string escapeXml(const std::string& str) {
    std::string result;
    result.reserve(str.size() + str.size() / 5);  // Reserve ~20% extra space
    
    for (char c : str) {
        switch (c) {
            case '&':  result += "&amp;"; break;
            case '<':  result += "&lt;"; break;
            case '>':  result += "&gt;"; break;
            case '"':  result += "&quot;"; break;
            case '\'': result += "&apos;"; break;
            default:   result += c; break;
        }
    }
    
    return result;
}

inline std::string unescapeXml(const std::string& str) {
    std::string result;
    result.reserve(str.size());
    
    for (size_t i = 0; i < str.size(); ++i) {
        if (str[i] == '&') {
            if (str.compare(i, 5, "&amp;") == 0) {
                result += '&'; i += 4;
            } else if (str.compare(i, 4, "&lt;") == 0) {
                result += '<'; i += 3;
            } else if (str.compare(i, 4, "&gt;") == 0) {
                result += '>'; i += 3;
            } else if (str.compare(i, 6, "&quot;") == 0) {
                result += '"'; i += 5;
            } else if (str.compare(i, 6, "&apos;") == 0) {
                result += '\''; i += 5;
            } else if (i + 1 < str.size() && str[i+1] == '#') {
                size_t end = str.find(';', i);
                if (end != std::string::npos) {
                    std::string num = str.substr(i+2, end-i-2);
                    int code = 0;
                    try {
                        if (!num.empty() && (num[0] == 'x' || num[0] == 'X')) {
                            code = std::stoi(num.substr(1), nullptr, 16);
                        } else {
                            code = std::stoi(num);
                        }
                    } catch (...) {
                        result += str[i];
                        continue;
                    }
                    if (code > 0 && code < 128) result += static_cast<char>(code);
                    i = end;
                } else {
                    result += str[i];
                }
            } else {
                result += str[i];
            }
        } else {
            result += str[i];
        }
    }
    
    return result;
}

inline std::string trim(const std::string& str) {
    size_t start = 0;
    size_t end = str.size();
    while (start < end && std::isspace(static_cast<unsigned char>(str[start]))) start++;
    while (end > start && std::isspace(static_cast<unsigned char>(str[end-1]))) end--;
    return str.substr(start, end - start);
}

inline std::string trimLeft(const std::string& str) {
    size_t start = 0;
    while (start < str.size() && std::isspace(static_cast<unsigned char>(str[start]))) start++;
    return str.substr(start);
}

inline std::string trimRight(const std::string& str) {
    size_t end = str.size();
    while (end > 0 && std::isspace(static_cast<unsigned char>(str[end-1]))) end--;
    return str.substr(0, end);
}

inline bool isValidXmlName(const std::string& name) {
    if (name.empty()) return false;
    
    char first = name[0];
    if (!std::isalpha(static_cast<unsigned char>(first)) && first != '_' && first != ':') {
        return false;
    }
    
    for (size_t i = 1; i < name.size(); ++i) {
        char c = name[i];
        if (!std::isalnum(static_cast<unsigned char>(c)) && 
            c != '_' && c != '-' && c != '.' && c != ':') {
            return false;
        }
    }
    
    return true;
}

inline bool isWhitespace(char c) {
    return c == ' ' || c == '\t' || c == '\n' || c == '\r';
}

inline std::string normalizeWhitespace(const std::string& str) {
    std::string result;
    result.reserve(str.size());
    bool lastWasSpace = false;
    
    for (char c : str) {
        if (isWhitespace(c)) {
            if (!lastWasSpace && !result.empty()) {
                result += ' ';
                lastWasSpace = true;
            }
        } else {
            result += c;
            lastWasSpace = false;
        }
    }
    
    return trimRight(result);
}

// ============================================================================
// Encoding Detection and Conversion
// ============================================================================

enum class Encoding {
    UTF8,
    UTF16LE,
    UTF16BE,
    UTF32LE,
    UTF32BE,
    ASCII,
    ISO_8859_1,
    Unknown
};

[[nodiscard]] inline std::string_view encodingToString(Encoding enc) {
    switch (enc) {
        case Encoding::UTF8: return "UTF-8";
        case Encoding::UTF16LE: return "UTF-16LE";
        case Encoding::UTF16BE: return "UTF-16BE";
        case Encoding::UTF32LE: return "UTF-32LE";
        case Encoding::UTF32BE: return "UTF-32BE";
        case Encoding::ASCII: return "ASCII";
        case Encoding::ISO_8859_1: return "ISO-8859-1";
        default: return "Unknown";
    }
}

class EncodingDetector {
public:
    [[nodiscard]] static Encoding detect(const std::string& content) {
        if (content.size() >= 4) {
            // Check BOM
            unsigned char b0 = static_cast<unsigned char>(content[0]);
            unsigned char b1 = static_cast<unsigned char>(content[1]);
            unsigned char b2 = static_cast<unsigned char>(content[2]);
            unsigned char b3 = static_cast<unsigned char>(content[3]);
            
            if (b0 == 0xEF && b1 == 0xBB && b2 == 0xBF) {
                return Encoding::UTF8;
            }
            if (b0 == 0xFF && b1 == 0xFE && b2 == 0x00 && b3 == 0x00) {
                return Encoding::UTF32LE;
            }
            if (b0 == 0x00 && b1 == 0x00 && b2 == 0xFE && b3 == 0xFF) {
                return Encoding::UTF32BE;
            }
            if (b0 == 0xFF && b1 == 0xFE) {
                return Encoding::UTF16LE;
            }
            if (b0 == 0xFE && b1 == 0xFF) {
                return Encoding::UTF16BE;
            }
        }
        
        // Check for encoding declaration
        auto pos = content.find("encoding=");
        if (pos != std::string::npos) {
            pos += 9;
            char quote = content[pos];
            if (quote == '"' || quote == '\'') {
                pos++;
                auto end = content.find(quote, pos);
                if (end != std::string::npos) {
                    std::string enc = content.substr(pos, end - pos);
                    std::transform(enc.begin(), enc.end(), enc.begin(), ::toupper);
                    if (enc == "UTF-8") return Encoding::UTF8;
                    if (enc == "UTF-16") return Encoding::UTF16LE;
                    if (enc == "ISO-8859-1") return Encoding::ISO_8859_1;
                    if (enc == "ASCII" || enc == "US-ASCII") return Encoding::ASCII;
                }
            }
        }
        
        return Encoding::UTF8; // Default
    }
    
    [[nodiscard]] static bool isValidUTF8(const std::string& str) {
        for (size_t i = 0; i < str.size(); ) {
            unsigned char c = static_cast<unsigned char>(str[i]);
            
            if (c <= 0x7F) {
                i++;
            } else if ((c & 0xE0) == 0xC0) {
                if (i + 1 >= str.size()) return false;
                if ((str[i+1] & 0xC0) != 0x80) return false;
                i += 2;
            } else if ((c & 0xF0) == 0xE0) {
                if (i + 2 >= str.size()) return false;
                if ((str[i+1] & 0xC0) != 0x80) return false;
                if ((str[i+2] & 0xC0) != 0x80) return false;
                i += 3;
            } else if ((c & 0xF8) == 0xF0) {
                if (i + 3 >= str.size()) return false;
                if ((str[i+1] & 0xC0) != 0x80) return false;
                if ((str[i+2] & 0xC0) != 0x80) return false;
                if ((str[i+3] & 0xC0) != 0x80) return false;
                i += 4;
            } else {
                return false;
            }
        }
        return true;
    }
    
    [[nodiscard]] static std::string removeBOM(const std::string& content) {
        if (content.size() >= 3) {
            unsigned char b0 = static_cast<unsigned char>(content[0]);
            unsigned char b1 = static_cast<unsigned char>(content[1]);
            unsigned char b2 = static_cast<unsigned char>(content[2]);
            
            if (b0 == 0xEF && b1 == 0xBB && b2 == 0xBF) {
                return content.substr(3);
            }
        }
        return content;
    }
};

// ============================================================================
// XML Attribute
// ============================================================================

class XmlAttribute {
private:
    std::string name_;
    std::string value_;
    std::string namespace_;

public:
    XmlAttribute() = default;
    XmlAttribute(std::string name, std::string value, std::string ns = "")
        : name_(std::move(name)), value_(std::move(value)), namespace_(std::move(ns)) {}

    [[nodiscard]] const std::string& name() const noexcept { return name_; }
    [[nodiscard]] const std::string& value() const noexcept { return value_; }
    [[nodiscard]] const std::string& getNamespace() const noexcept { return namespace_; }

    void setName(std::string name) { name_ = std::move(name); }
    void setValue(std::string value) { value_ = std::move(value); }
    void setNamespace(std::string ns) { namespace_ = std::move(ns); }

    [[nodiscard]] std::string toString() const {
        std::ostringstream oss;
        if (!namespace_.empty()) {
            oss << namespace_ << ":";
        }
        oss << name_ << "=\"" << escapeXml(value_) << "\"";
        return oss.str();
    }
    
    [[nodiscard]] bool operator==(const XmlAttribute& other) const {
        return name_ == other.name_ && value_ == other.value_ && namespace_ == other.namespace_;
    }
};

// ============================================================================
// Node Type Enumeration
// ============================================================================

enum class NodeType {
    Element,
    Text,
    Comment,
    CData,
    ProcessingInstruction,
    Document,
    DocumentType,
    DocumentFragment
};

[[nodiscard]] inline std::string_view nodeTypeToString(NodeType type) {
    switch (type) {
        case NodeType::Element: return "Element";
        case NodeType::Text: return "Text";
        case NodeType::Comment: return "Comment";
        case NodeType::CData: return "CData";
        case NodeType::ProcessingInstruction: return "ProcessingInstruction";
        case NodeType::Document: return "Document";
        case NodeType::DocumentType: return "DocumentType";
        case NodeType::DocumentFragment: return "DocumentFragment";
        default: return "Unknown";
    }
}

// ============================================================================
// XML Node Base Class
// ============================================================================

class XmlNode : public std::enable_shared_from_this<XmlNode> {
private:
    std::weak_ptr<XmlNode> parent_;
    size_t depth_{0};

public:
    virtual ~XmlNode() = default;

    [[nodiscard]] virtual NodeType type() const = 0;
    [[nodiscard]] virtual std::string toXmlString(size_t indent = 0) const = 0;
    [[nodiscard]] virtual std::shared_ptr<XmlNode> clone() const = 0;
    [[nodiscard]] virtual bool equals(const XmlNode& other) const = 0;

    void setParent(std::weak_ptr<XmlNode> parent) { parent_ = std::move(parent); }
    [[nodiscard]] std::weak_ptr<XmlNode> parent() const { return parent_; }
    
    void setDepth(size_t depth) { depth_ = depth; }
    [[nodiscard]] size_t depth() const { return depth_; }
    
    [[nodiscard]] std::shared_ptr<XmlNode> getParent() const {
        return parent_.lock();
    }
    
    [[nodiscard]] std::vector<std::shared_ptr<XmlNode>> getAncestors() const {
        std::vector<std::shared_ptr<XmlNode>> ancestors;
        auto current = parent_.lock();
        while (current) {
            ancestors.push_back(current);
            current = current->parent_.lock();
        }
        return ancestors;
    }
};

// ============================================================================
// XmlText - Text Content Node
// ============================================================================

class XmlText : public XmlNode {
private:
    std::string content_;
    bool preserveWhitespace_{false};

public:
    explicit XmlText(std::string content = "", bool preserve = false) 
        : content_(std::move(content)), preserveWhitespace_(preserve) {}

    [[nodiscard]] NodeType type() const override { return NodeType::Text; }
    
    [[nodiscard]] const std::string& content() const noexcept { return content_; }
    void setContent(std::string content) { content_ = std::move(content); }
    
    [[nodiscard]] bool preserveWhitespace() const noexcept { return preserveWhitespace_; }
    void setPreserveWhitespace(bool preserve) { preserveWhitespace_ = preserve; }

    [[nodiscard]] std::string toXmlString(size_t = 0) const override {
        return escapeXml(content_);
    }
    
    [[nodiscard]] std::shared_ptr<XmlNode> clone() const override {
        return std::make_shared<XmlText>(content_, preserveWhitespace_);
    }
    
    [[nodiscard]] bool equals(const XmlNode& other) const override {
        if (other.type() != NodeType::Text) return false;
        const auto& otherText = static_cast<const XmlText&>(other);
        return content_ == otherText.content_;
    }
};

// ============================================================================
// XmlComment - Comment Node
// ============================================================================

class XmlComment : public XmlNode {
private:
    std::string comment_;

public:
    explicit XmlComment(std::string comment = "") : comment_(std::move(comment)) {}

    [[nodiscard]] NodeType type() const override { return NodeType::Comment; }
    
    [[nodiscard]] const std::string& comment() const noexcept { return comment_; }
    [[nodiscard]] const std::string& content() const noexcept { return comment_; }  // Alias
    void setComment(std::string comment) { comment_ = std::move(comment); }

    [[nodiscard]] std::string toXmlString(size_t indent = 0) const override {
        std::string indentStr(indent * 2, ' ');
        return indentStr + "<!-- " + comment_ + " -->";
    }
    
    [[nodiscard]] std::shared_ptr<XmlNode> clone() const override {
        return std::make_shared<XmlComment>(comment_);
    }
    
    [[nodiscard]] bool equals(const XmlNode& other) const override {
        if (other.type() != NodeType::Comment) return false;
        const auto& otherComment = static_cast<const XmlComment&>(other);
        return comment_ == otherComment.comment_;
    }
};

// ============================================================================
// XmlCData - CDATA Section
// ============================================================================

class XmlCData : public XmlNode {
private:
    std::string content_;

public:
    explicit XmlCData(std::string content = "") : content_(std::move(content)) {}

    [[nodiscard]] NodeType type() const override { return NodeType::CData; }
    
    [[nodiscard]] const std::string& content() const noexcept { return content_; }
    void setContent(std::string content) { content_ = std::move(content); }

    [[nodiscard]] std::string toXmlString(size_t indent = 0) const override {
        std::string indentStr(indent * 2, ' ');
        return indentStr + "<![CDATA[" + content_ + "]]>";
    }
    
    [[nodiscard]] std::shared_ptr<XmlNode> clone() const override {
        return std::make_shared<XmlCData>(content_);
    }
    
    [[nodiscard]] bool equals(const XmlNode& other) const override {
        if (other.type() != NodeType::CData) return false;
        const auto& otherCData = static_cast<const XmlCData&>(other);
        return content_ == otherCData.content_;
    }
};

// ============================================================================
// XmlProcessingInstruction
// ============================================================================

class XmlProcessingInstruction : public XmlNode {
private:
    std::string target_;
    std::string data_;

public:
    XmlProcessingInstruction(std::string target, std::string data = "")
        : target_(std::move(target)), data_(std::move(data)) {}

    [[nodiscard]] NodeType type() const override { return NodeType::ProcessingInstruction; }
    
    [[nodiscard]] const std::string& target() const noexcept { return target_; }
    [[nodiscard]] const std::string& data() const noexcept { return data_; }
    
    void setTarget(std::string target) { target_ = std::move(target); }
    void setData(std::string data) { data_ = std::move(data); }

    [[nodiscard]] std::string toXmlString(size_t indent = 0) const override {
        std::string indentStr(indent * 2, ' ');
        if (data_.empty()) {
            return indentStr + "<?" + target_ + "?>";
        }
        return indentStr + "<?" + target_ + " " + data_ + "?>";
    }
    
    [[nodiscard]] std::shared_ptr<XmlNode> clone() const override {
        return std::make_shared<XmlProcessingInstruction>(target_, data_);
    }
    
    [[nodiscard]] bool equals(const XmlNode& other) const override {
        if (other.type() != NodeType::ProcessingInstruction) return false;
        const auto& otherPI = static_cast<const XmlProcessingInstruction&>(other);
        return target_ == otherPI.target_ && data_ == otherPI.data_;
    }
};

// ============================================================================
// XmlElement - Enhanced Element Node
// ============================================================================

class XmlElement : public XmlNode {
private:
    std::string tag_;
    std::string namespace_;
    std::string prefix_;
    std::unordered_map<std::string, std::string> attributes_;
    std::vector<std::shared_ptr<XmlNode>> children_;
    mutable std::map<std::string, std::vector<std::shared_ptr<XmlElement>>> queryCache_;

public:
    explicit XmlElement(std::string tag, std::string ns = "", std::string prefix = "")
        : tag_(std::move(tag)), namespace_(std::move(ns)), prefix_(std::move(prefix)) {}

    [[nodiscard]] NodeType type() const override { return NodeType::Element; }

    // Tag operations
    [[nodiscard]] const std::string& tag() const noexcept { return tag_; }
    [[nodiscard]] const std::string& name() const noexcept { return tag_; }  // Alias for tag()
    void setTag(std::string tag) { tag_ = std::move(tag); }
    void setName(std::string name) { tag_ = std::move(name); }  // Alias for setTag()
    
    // Namespace operations
    [[nodiscard]] const std::string& getNamespace() const noexcept { return namespace_; }
    [[nodiscard]] const std::string& getPrefix() const noexcept { return prefix_; }
    void setNamespace(std::string ns) { namespace_ = std::move(ns); }
    void setPrefix(std::string prefix) { prefix_ = std::move(prefix); }
    
    [[nodiscard]] std::string getQualifiedName() const {
        if (!prefix_.empty()) {
            return prefix_ + ":" + tag_;
        }
        return tag_;
    }
    
    [[nodiscard]] std::string getLocalName() const {
        return tag_;
    }

    // Attribute operations
    void setAttribute(const std::string& name, const std::string& value) {
        attributes_[name] = value;
    }
    
    void setAttributes(const std::map<std::string, std::string>& attrs) {
        for (const auto& [name, value] : attrs) {
            attributes_[name] = value;
        }
    }

    [[nodiscard]] std::optional<std::string> getAttribute(const std::string& name) const {
        auto it = attributes_.find(name);
        if (it != attributes_.end()) {
            return it->second;
        }
        return std::nullopt;
    }
    
    // Convenience method: returns empty string if attribute not found
    [[nodiscard]] std::string attribute(const std::string& name) const {
        auto it = attributes_.find(name);
        return it != attributes_.end() ? it->second : "";
    }
    
    [[nodiscard]] std::string getAttributeOr(const std::string& name, const std::string& defaultValue) const {
        auto it = attributes_.find(name);
        return it != attributes_.end() ? it->second : defaultValue;
    }

    [[nodiscard]] bool hasAttribute(const std::string& name) const {
        return attributes_.contains(name);
    }

    void removeAttribute(const std::string& name) {
        attributes_.erase(name);
    }
    
    void clearAttributes() {
        attributes_.clear();
    }

    [[nodiscard]] const std::unordered_map<std::string, std::string>& attributes() const noexcept {
        return attributes_;
    }
    
    [[nodiscard]] std::map<std::string, std::string> getSortedAttributes() const {
        return std::map<std::string, std::string>(attributes_.begin(), attributes_.end());
    }
    
    [[nodiscard]] size_t attributeCount() const noexcept {
        return attributes_.size();
    }

    // Child operations
    void appendChild(std::shared_ptr<XmlNode> child) {
        if (child) {
            child->setParent(weak_from_this());
            child->setDepth(depth() + 1);
            
            if (child->depth() > config::MAX_DEPTH) {
                throw std::runtime_error("Maximum nesting depth exceeded");
            }
            
            children_.push_back(std::move(child));
            queryCache_.clear();
        }
    }
    
    // Alias for appendChild
    void addChild(std::shared_ptr<XmlNode> child) {
        appendChild(std::move(child));
    }
    
    // Convenience method to add text content
    void addText(const std::string& text) {
        appendChild(std::make_shared<XmlText>(text));
    }
    
    void prependChild(std::shared_ptr<XmlNode> child) {
        if (child) {
            child->setParent(weak_from_this());
            child->setDepth(depth() + 1);
            children_.insert(children_.begin(), std::move(child));
            queryCache_.clear();
        }
    }

    void insertChild(size_t index, std::shared_ptr<XmlNode> child) {
        if (index > children_.size()) {
            throw std::out_of_range("Index out of range");
        }
        if (child) {
            child->setParent(weak_from_this());
            child->setDepth(depth() + 1);
            children_.insert(children_.begin() + static_cast<std::ptrdiff_t>(index), std::move(child));
            queryCache_.clear();
        }
    }
    
    void insertChildBefore(const std::shared_ptr<XmlNode>& reference, std::shared_ptr<XmlNode> child) {
        auto it = std::find(children_.begin(), children_.end(), reference);
        if (it != children_.end()) {
            child->setParent(weak_from_this());
            child->setDepth(depth() + 1);
            children_.insert(it, std::move(child));
            queryCache_.clear();
        }
    }
    
    void insertChildAfter(const std::shared_ptr<XmlNode>& reference, std::shared_ptr<XmlNode> child) {
        auto it = std::find(children_.begin(), children_.end(), reference);
        if (it != children_.end()) {
            child->setParent(weak_from_this());
            child->setDepth(depth() + 1);
            children_.insert(it + 1, std::move(child));
            queryCache_.clear();
        }
    }

    void removeChild(size_t index) {
        if (index >= children_.size()) {
            throw std::out_of_range("Index out of range");
        }
        children_.erase(children_.begin() + static_cast<std::ptrdiff_t>(index));
        queryCache_.clear();
    }
    
    bool removeChild(const std::shared_ptr<XmlNode>& child) {
        auto it = std::find(children_.begin(), children_.end(), child);
        if (it != children_.end()) {
            children_.erase(it);
            queryCache_.clear();
            return true;
        }
        return false;
    }
    
    void replaceChild(const std::shared_ptr<XmlNode>& oldChild, std::shared_ptr<XmlNode> newChild) {
        auto it = std::find(children_.begin(), children_.end(), oldChild);
        if (it != children_.end()) {
            newChild->setParent(weak_from_this());
            newChild->setDepth(depth() + 1);
            *it = std::move(newChild);
            queryCache_.clear();
        }
    }
    
    void clearChildren() {
        children_.clear();
        queryCache_.clear();
    }
    
    void moveChild(size_t fromIndex, size_t toIndex) {
        if (fromIndex >= children_.size() || toIndex >= children_.size()) {
            throw std::out_of_range("Index out of range");
        }
        auto child = children_[fromIndex];
        children_.erase(children_.begin() + static_cast<std::ptrdiff_t>(fromIndex));
        children_.insert(children_.begin() + static_cast<std::ptrdiff_t>(toIndex), std::move(child));
        queryCache_.clear();
    }

    [[nodiscard]] const std::vector<std::shared_ptr<XmlNode>>& children() const noexcept {
        return children_;
    }

    [[nodiscard]] size_t childCount() const noexcept {
        return children_.size();
    }
    
    [[nodiscard]] bool hasChildren() const noexcept {
        return !children_.empty();
    }
    
    [[nodiscard]] std::shared_ptr<XmlNode> getChild(size_t index) const {
        if (index >= children_.size()) {
            throw std::out_of_range("Index out of range");
        }
        return children_[index];
    }
    
    [[nodiscard]] std::shared_ptr<XmlNode> firstChild() const {
        return children_.empty() ? nullptr : children_.front();
    }
    
    [[nodiscard]] std::shared_ptr<XmlNode> lastChild() const {
        return children_.empty() ? nullptr : children_.back();
    }

    // Query operations
    [[nodiscard]] std::vector<std::shared_ptr<XmlElement>> getElementsByTag(const std::string& tag) const {
        std::vector<std::shared_ptr<XmlElement>> result;
        for (const auto& child : children_) {
            if (auto elem = std::dynamic_pointer_cast<XmlElement>(child)) {
                if (elem->tag() == tag) {
                    result.push_back(elem);
                }
            }
        }
        return result;
    }
    
    // Convenience method: get first child element by tag name
    [[nodiscard]] std::shared_ptr<XmlElement> getChild(const std::string& tag) const {
        for (const auto& child : children_) {
            if (auto elem = std::dynamic_pointer_cast<XmlElement>(child)) {
                if (elem->tag() == tag) {
                    return elem;
                }
            }
        }
        return nullptr;
    }

    [[nodiscard]] std::shared_ptr<XmlElement> getFirstChildByTag(const std::string& tag) const {
        for (const auto& child : children_) {
            if (auto elem = std::dynamic_pointer_cast<XmlElement>(child)) {
                if (elem->tag() == tag) {
                    return elem;
                }
            }
        }
        return nullptr;
    }
    
    [[nodiscard]] std::shared_ptr<XmlElement> getLastChildByTag(const std::string& tag) const {
        for (auto it = children_.rbegin(); it != children_.rend(); ++it) {
            if (auto elem = std::dynamic_pointer_cast<XmlElement>(*it)) {
                if (elem->tag() == tag) {
                    return elem;
                }
            }
        }
        return nullptr;
    }
    
    template<Predicate<std::shared_ptr<XmlElement>> F>
    [[nodiscard]] std::shared_ptr<XmlElement> findIf(F&& predicate) const {
        for (const auto& child : children_) {
            if (auto elem = std::dynamic_pointer_cast<XmlElement>(child)) {
                if (predicate(elem)) {
                    return elem;
                }
            }
        }
        return nullptr;
    }
    
    template<Predicate<std::shared_ptr<XmlElement>> F>
    [[nodiscard]] std::vector<std::shared_ptr<XmlElement>> findAllIf(F&& predicate) const {
        std::vector<std::shared_ptr<XmlElement>> result;
        for (const auto& child : children_) {
            if (auto elem = std::dynamic_pointer_cast<XmlElement>(child)) {
                if (predicate(elem)) {
                    result.push_back(elem);
                }
            }
        }
        return result;
    }
    
    [[nodiscard]] std::shared_ptr<XmlElement> findRecursive(const std::string& tag) const {
        for (const auto& child : children_) {
            if (auto elem = std::dynamic_pointer_cast<XmlElement>(child)) {
                if (elem->tag() == tag) {
                    return elem;
                }
                auto found = elem->findRecursive(tag);
                if (found) {
                    return found;
                }
            }
        }
        return nullptr;
    }
    
    [[nodiscard]] std::vector<std::shared_ptr<XmlElement>> findAllRecursive(const std::string& tag) const {
        std::vector<std::shared_ptr<XmlElement>> result;
        findAllRecursiveImpl(tag, result);
        return result;
    }
    
    template<Predicate<std::shared_ptr<XmlElement>> F>
    [[nodiscard]] std::shared_ptr<XmlElement> findRecursiveIf(F&& predicate) const {
        for (const auto& child : children_) {
            if (auto elem = std::dynamic_pointer_cast<XmlElement>(child)) {
                if (predicate(elem)) {
                    return elem;
                }
                auto found = elem->findRecursiveIf(std::forward<F>(predicate));
                if (found) {
                    return found;
                }
            }
        }
        return nullptr;
    }
    
    [[nodiscard]] std::shared_ptr<XmlElement> getElementById(const std::string& id) const {
        return findRecursiveIf([&id](const auto& elem) {
            auto idAttr = elem->getAttribute("id");
            return idAttr && *idAttr == id;
        });
    }

    // Text operations
    void setText(const std::string& text) {
        children_.clear();
        if (!text.empty()) {
            children_.push_back(std::make_shared<XmlText>(text));
        }
        queryCache_.clear();
    }
    
    void appendText(const std::string& text) {
        if (!text.empty()) {
            children_.push_back(std::make_shared<XmlText>(text));
            queryCache_.clear();
        }
    }

    [[nodiscard]] std::string getText() const {
        std::string result;
        for (const auto& child : children_) {
            if (auto textNode = std::dynamic_pointer_cast<XmlText>(child)) {
                result += textNode->content();
            } else if (auto cdataNode = std::dynamic_pointer_cast<XmlCData>(child)) {
                result += cdataNode->content();
            }
        }
        return result;
    }
    
    [[nodiscard]] std::string getAllText() const {
        std::string result;
        for (const auto& child : children_) {
            if (auto textNode = std::dynamic_pointer_cast<XmlText>(child)) {
                result += textNode->content();
            } else if (auto cdataNode = std::dynamic_pointer_cast<XmlCData>(child)) {
                result += cdataNode->content();
            } else if (auto elem = std::dynamic_pointer_cast<XmlElement>(child)) {
                result += elem->getAllText();
            }
        }
        return result;
    }
    
    [[nodiscard]] std::string getTextContent() const {
        return normalizeWhitespace(getAllText());
    }
    
    // Get CDATA sections
    [[nodiscard]] std::vector<std::shared_ptr<XmlCData>> getCData() const {
        std::vector<std::shared_ptr<XmlCData>> result;
        for (const auto& child : children_) {
            if (auto cdata = std::dynamic_pointer_cast<XmlCData>(child)) {
                result.push_back(cdata);
            }
        }
        return result;
    }
    
    // Get comments
    [[nodiscard]] std::vector<std::shared_ptr<XmlComment>> getComments() const {
        std::vector<std::shared_ptr<XmlComment>> result;
        for (const auto& child : children_) {
            if (auto comment = std::dynamic_pointer_cast<XmlComment>(child)) {
                result.push_back(comment);
            }
        }
        return result;
    }
    
    // Find all child elements by tag (convenience alias - searches recursively)
    [[nodiscard]] std::vector<std::shared_ptr<XmlElement>> findAll(const std::string& tag) const {
        return findAllRecursive(tag);
    }

    // Serialization
    [[nodiscard]] std::string toXmlString(size_t indent = 0) const override {
        std::ostringstream oss;
        toXmlStringImpl(oss, indent, true);
        return oss.str();
    }
    
    [[nodiscard]] std::string toMinifiedXml() const {
        std::ostringstream oss;
        toXmlStringImpl(oss, 0, false);
        return oss.str();
    }
    
    [[nodiscard]] std::shared_ptr<XmlNode> clone() const override {
        auto cloned = std::make_shared<XmlElement>(tag_, namespace_, prefix_);
        cloned->attributes_ = attributes_;
        
        for (const auto& child : children_) {
            cloned->appendChild(child->clone());
        }
        
        return cloned;
    }
    
    [[nodiscard]] bool equals(const XmlNode& other) const override {
        if (other.type() != NodeType::Element) return false;
        const auto& otherElem = static_cast<const XmlElement&>(other);
        
        if (tag_ != otherElem.tag_) return false;
        if (namespace_ != otherElem.namespace_) return false;
        if (prefix_ != otherElem.prefix_) return false;
        if (attributes_ != otherElem.attributes_) return false;
        if (children_.size() != otherElem.children_.size()) return false;
        
        for (size_t i = 0; i < children_.size(); ++i) {
            if (!children_[i]->equals(*otherElem.children_[i])) {
                return false;
            }
        }
        
        return true;
    }
    
    // Statistics
    struct Statistics {
        size_t elementCount{0};
        size_t attributeCount{0};
        size_t textNodeCount{0};
        size_t commentCount{0};
        size_t cdataCount{0};
        size_t piCount{0};
        size_t maxDepth{0};
        size_t totalSize{0};
        std::map<std::string, size_t> tagFrequency;
        std::map<std::string, size_t> attributeFrequency;
    };
    
    [[nodiscard]] Statistics getStatistics() const {
        Statistics stats;
        collectStatistics(stats, 0);
        return stats;
    }
    
    // Visitor pattern
    template<typename F>
    void visit(F&& visitor) const {
        visitor(*this);
        for (const auto& child : children_) {
            if (auto elem = std::dynamic_pointer_cast<XmlElement>(child)) {
                elem->visit(std::forward<F>(visitor));
            }
        }
    }
    
    // Transform
    template<Transformer<XmlElement> F>
    void transform(F&& transformer) {
        transformer(*this);
        for (const auto& child : children_) {
            if (auto elem = std::dynamic_pointer_cast<XmlElement>(child)) {
                elem->transform(std::forward<F>(transformer));
            }
        }
    }
    
    // ============================================================================
    // v4.2.8 Enhancements
    // ============================================================================
    
    // Get XPath-style path to this element
    [[nodiscard]] std::string getPath() const {
        std::vector<std::string> parts;
        
        // Add current element
        parts.push_back(tag_);
        
        // Walk up the tree using public parent() method
        auto current = parent().lock();
        while (current) {
            if (auto elem = std::dynamic_pointer_cast<XmlElement>(current)) {
                parts.push_back(elem->tag());
            }
            current = current->parent().lock();
        }
        
        // Reverse and join
        std::string path;
        for (auto it = parts.rbegin(); it != parts.rend(); ++it) {
            path += "/" + *it;
        }
        return path.empty() ? "/" : path;
    }
    
    // Get text content of a named child element
    [[nodiscard]] std::string getChildText(const std::string& childTag) const {
        auto child = getFirstChildByTag(childTag);
        return child ? child->getText() : "";
    }
    
    // Get text content of a named child element with default value
    [[nodiscard]] std::string getChildTextOr(const std::string& childTag, const std::string& defaultValue) const {
        auto child = getFirstChildByTag(childTag);
        return child ? child->getText() : defaultValue;
    }
    
    // Check if element has any child elements (not just any children)
    [[nodiscard]] bool hasChildElements() const noexcept {
        return std::any_of(children_.begin(), children_.end(),
            [](const auto& child) { return child->type() == NodeType::Element; });
    }
    
    // Count children matching a tag
    [[nodiscard]] size_t countChildrenByTag(const std::string& tag) const {
        return std::count_if(children_.begin(), children_.end(),
            [&tag](const auto& child) {
                if (auto elem = std::dynamic_pointer_cast<XmlElement>(child)) {
                    return elem->tag() == tag;
                }
                return false;
            });
    }
    
    // Count children matching a predicate
    template<Predicate<std::shared_ptr<XmlElement>> F>
    [[nodiscard]] size_t countIf(F&& predicate) const {
        size_t count = 0;
        for (const auto& child : children_) {
            if (auto elem = std::dynamic_pointer_cast<XmlElement>(child)) {
                if (predicate(elem)) {
                    ++count;
                }
            }
        }
        return count;
    }
    
    // Remove all children with a specific tag
    size_t removeAllChildrenByTag(const std::string& tag) {
        size_t removed = 0;
        auto it = children_.begin();
        while (it != children_.end()) {
            if (auto elem = std::dynamic_pointer_cast<XmlElement>(*it)) {
                if (elem->tag() == tag) {
                    it = children_.erase(it);
                    ++removed;
                    continue;
                }
            }
            ++it;
        }
        if (removed > 0) {
            queryCache_.clear();
        }
        return removed;
    }
    
    // Swap two children by index
    void swapChildren(size_t index1, size_t index2) {
        if (index1 >= children_.size() || index2 >= children_.size()) {
            throw std::out_of_range("Index out of range");
        }
        std::swap(children_[index1], children_[index2]);
        queryCache_.clear();
    }
    
    // Sort child elements by tag name
    void sortChildrenByTag(bool ascending = true) {
        std::stable_sort(children_.begin(), children_.end(),
            [ascending](const auto& a, const auto& b) {
                auto elemA = std::dynamic_pointer_cast<XmlElement>(a);
                auto elemB = std::dynamic_pointer_cast<XmlElement>(b);
                
                // Non-element nodes go to the end
                if (!elemA && !elemB) return false;
                if (!elemA) return false;
                if (!elemB) return true;
                
                return ascending ? (elemA->tag() < elemB->tag()) : (elemA->tag() > elemB->tag());
            });
        queryCache_.clear();
    }
    
    // Get attribute as integer
    [[nodiscard]] std::optional<int> getAttributeAsInt(const std::string& name) const {
        auto value = getAttribute(name);
        if (!value) return std::nullopt;
        try {
            return std::stoi(*value);
        } catch (...) {
            return std::nullopt;
        }
    }
    
    // Get attribute as integer with default
    [[nodiscard]] int getAttributeAsIntOr(const std::string& name, int defaultValue) const {
        return getAttributeAsInt(name).value_or(defaultValue);
    }
    
    // Get attribute as double
    [[nodiscard]] std::optional<double> getAttributeAsDouble(const std::string& name) const {
        auto value = getAttribute(name);
        if (!value) return std::nullopt;
        try {
            return std::stod(*value);
        } catch (...) {
            return std::nullopt;
        }
    }
    
    // Get attribute as double with default
    [[nodiscard]] double getAttributeAsDoubleOr(const std::string& name, double defaultValue) const {
        return getAttributeAsDouble(name).value_or(defaultValue);
    }
    
    // Get attribute as boolean
    [[nodiscard]] std::optional<bool> getAttributeAsBool(const std::string& name) const {
        auto value = getAttribute(name);
        if (!value) return std::nullopt;
        
        std::string lower = *value;
        std::transform(lower.begin(), lower.end(), lower.begin(), ::tolower);
        
        if (lower == "true" || lower == "yes" || lower == "1" || lower == "on") {
            return true;
        }
        if (lower == "false" || lower == "no" || lower == "0" || lower == "off") {
            return false;
        }
        return std::nullopt;
    }
    
    // Get attribute as boolean with default
    [[nodiscard]] bool getAttributeAsBoolOr(const std::string& name, bool defaultValue) const {
        return getAttributeAsBool(name).value_or(defaultValue);
    }
    
    // Get child element count (elements only, not all nodes)
    [[nodiscard]] size_t childElementCount() const noexcept {
        return std::count_if(children_.begin(), children_.end(),
            [](const auto& child) { return child->type() == NodeType::Element; });
    }
    
    // Get all child elements (convenience method)
    [[nodiscard]] std::vector<std::shared_ptr<XmlElement>> getChildElements() const {
        std::vector<std::shared_ptr<XmlElement>> result;
        for (const auto& child : children_) {
            if (auto elem = std::dynamic_pointer_cast<XmlElement>(child)) {
                result.push_back(elem);
            }
        }
        return result;
    }
    
    // ============================================================================
    // v4.2.8 Additional Improvements - Sibling Navigation
    // ============================================================================
    
    // Get next sibling element
    [[nodiscard]] std::shared_ptr<XmlElement> getNextSibling() const {
        auto parentPtr = getParent();
        if (!parentPtr) return nullptr;
        
        auto parentElem = std::dynamic_pointer_cast<XmlElement>(parentPtr);
        if (!parentElem) return nullptr;
        
        const auto& siblings = parentElem->children();
        bool foundSelf = false;
        
        for (const auto& sibling : siblings) {
            if (foundSelf) {
                if (auto elem = std::dynamic_pointer_cast<XmlElement>(sibling)) {
                    return elem;
                }
            }
            if (sibling.get() == this) {
                foundSelf = true;
            }
        }
        return nullptr;
    }
    
    // Get previous sibling element
    [[nodiscard]] std::shared_ptr<XmlElement> getPreviousSibling() const {
        auto parentPtr = getParent();
        if (!parentPtr) return nullptr;
        
        auto parentElem = std::dynamic_pointer_cast<XmlElement>(parentPtr);
        if (!parentElem) return nullptr;
        
        const auto& siblings = parentElem->children();
        std::shared_ptr<XmlElement> previous = nullptr;
        
        for (const auto& sibling : siblings) {
            if (sibling.get() == this) {
                return previous;
            }
            if (auto elem = std::dynamic_pointer_cast<XmlElement>(sibling)) {
                previous = elem;
            }
        }
        return nullptr;
    }
    
    // Get index among siblings
    [[nodiscard]] std::optional<size_t> getSiblingIndex() const {
        auto parentPtr = getParent();
        if (!parentPtr) return std::nullopt;
        
        auto parentElem = std::dynamic_pointer_cast<XmlElement>(parentPtr);
        if (!parentElem) return std::nullopt;
        
        const auto& siblings = parentElem->children();
        for (size_t i = 0; i < siblings.size(); ++i) {
            if (siblings[i].get() == this) {
                return i;
            }
        }
        return std::nullopt;
    }
    
    // Check if first/last child
    [[nodiscard]] bool isFirstChild() const {
        auto parentPtr = getParent();
        if (!parentPtr) return false;
        auto parentElem = std::dynamic_pointer_cast<XmlElement>(parentPtr);
        if (!parentElem || parentElem->children().empty()) return false;
        return parentElem->children().front().get() == this;
    }
    
    [[nodiscard]] bool isLastChild() const {
        auto parentPtr = getParent();
        if (!parentPtr) return false;
        auto parentElem = std::dynamic_pointer_cast<XmlElement>(parentPtr);
        if (!parentElem || parentElem->children().empty()) return false;
        return parentElem->children().back().get() == this;
    }
    
    // ============================================================================
    // v4.2.8 Additional Improvements - Element Creation
    // ============================================================================
    
    // Create and append a child element
    std::shared_ptr<XmlElement> createChild(const std::string& childTag) {
        auto child = std::make_shared<XmlElement>(childTag);
        appendChild(child);
        return child;
    }
    
    // Create and append a child element with text
    std::shared_ptr<XmlElement> createChild(const std::string& childTag, const std::string& text) {
        auto child = std::make_shared<XmlElement>(childTag);
        child->setText(text);
        appendChild(child);
        return child;
    }
    
    // Create and append a child element with attributes
    std::shared_ptr<XmlElement> createChild(const std::string& childTag, 
                                             const std::map<std::string, std::string>& attrs) {
        auto child = std::make_shared<XmlElement>(childTag);
        child->setAttributes(attrs);
        appendChild(child);
        return child;
    }
    
    // ============================================================================
    // v4.2.8 Additional Improvements - Text Utilities
    // ============================================================================
    
    // Check if element has any text content
    [[nodiscard]] bool hasTextContent() const noexcept {
        for (const auto& child : children_) {
            if (child->type() == NodeType::Text || child->type() == NodeType::CData) {
                return true;
            }
        }
        return false;
    }
    
    // Check if element has specific text
    [[nodiscard]] bool hasText(const std::string& text) const {
        return getText() == text;
    }
    
    // Get trimmed text content
    [[nodiscard]] std::string getTrimmedText() const {
        return trim(getText());
    }
    
    // Get all text nodes
    [[nodiscard]] std::vector<std::shared_ptr<XmlText>> getTextNodes() const {
        std::vector<std::shared_ptr<XmlText>> result;
        for (const auto& child : children_) {
            if (auto text = std::dynamic_pointer_cast<XmlText>(child)) {
                result.push_back(text);
            }
        }
        return result;
    }
    
    // ============================================================================
    // v4.2.8 Additional Improvements - Attribute Utilities
    // ============================================================================
    
    // Get attributes as vector of pairs
    [[nodiscard]] std::vector<std::pair<std::string, std::string>> getAttributeList() const {
        std::vector<std::pair<std::string, std::string>> result;
        result.reserve(attributes_.size());
        for (const auto& [name, value] : attributes_) {
            result.emplace_back(name, value);
        }
        return result;
    }
    
    // Set multiple attributes from vector
    void setAttributeList(const std::vector<std::pair<std::string, std::string>>& attrs) {
        for (const auto& [name, value] : attrs) {
            attributes_[name] = value;
        }
    }
    
    // Copy attributes from another element
    void copyAttributesFrom(const XmlElement& other) {
        for (const auto& [name, value] : other.attributes_) {
            attributes_[name] = value;
        }
    }
    
    // ============================================================================
    // v4.2.8 Additional Improvements - Comparison
    // ============================================================================
    
    // Check structural equality (tag and children structure)
    [[nodiscard]] bool structurallyEquals(const XmlElement& other) const {
        if (tag_ != other.tag_) return false;
        if (children_.size() != other.children_.size()) return false;
        
        for (size_t i = 0; i < children_.size(); ++i) {
            if (children_[i]->type() != other.children_[i]->type()) return false;
            if (auto elem = std::dynamic_pointer_cast<XmlElement>(children_[i])) {
                auto otherElem = std::dynamic_pointer_cast<XmlElement>(other.children_[i]);
                if (!otherElem || !elem->structurallyEquals(*otherElem)) return false;
            }
        }
        return true;
    }

private:
    void findAllRecursiveImpl(const std::string& tag, std::vector<std::shared_ptr<XmlElement>>& result) const {
        for (const auto& child : children_) {
            if (auto elem = std::dynamic_pointer_cast<XmlElement>(child)) {
                if (elem->tag() == tag) {
                    result.push_back(elem);
                }
                elem->findAllRecursiveImpl(tag, result);
            }
        }
    }
    
    void toXmlStringImpl(std::ostringstream& oss, size_t indent, bool pretty) const {
        std::string indentStr = pretty ? std::string(indent * 2, ' ') : "";
        std::string newline = pretty ? "\n" : "";

        oss << indentStr << "<" << getQualifiedName();

        // Attributes (sorted for consistency)
        std::vector<std::string> attrNames;
        attrNames.reserve(attributes_.size());
        for (const auto& [name, _] : attributes_) {
            attrNames.push_back(name);
        }
        std::sort(attrNames.begin(), attrNames.end());
        
        for (const auto& name : attrNames) {
            oss << " " << name << "=\"" << escapeXml(attributes_.at(name)) << "\"";
        }

        if (children_.empty()) {
            oss << " />";
            return;
        }

        oss << ">";

        bool onlyText = std::ranges::all_of(children_, [](const auto& child) {
            return child->type() == NodeType::Text;
        });

        if (onlyText && children_.size() == 1) {
            oss << children_[0]->toXmlString(0);
        } else {
            oss << newline;
            for (const auto& child : children_) {
                if (pretty) {
                    oss << child->toXmlString(indent + 1) << newline;
                } else {
                    oss << child->toXmlString(0);
                }
            }
            oss << indentStr;
        }

        oss << "</" << getQualifiedName() << ">";
    }
    
    void collectStatistics(Statistics& stats, size_t currentDepth) const {
        stats.elementCount++;
        stats.attributeCount += attributes_.size();
        stats.maxDepth = std::max(stats.maxDepth, currentDepth);
        stats.totalSize += sizeof(*this) + tag_.size() + namespace_.size() + prefix_.size();
        stats.tagFrequency[tag_]++;
        
        for (const auto& [name, _] : attributes_) {
            stats.attributeFrequency[name]++;
        }
        
        for (const auto& child : children_) {
            switch (child->type()) {
                case NodeType::Element:
                    if (auto elem = std::dynamic_pointer_cast<XmlElement>(child)) {
                        elem->collectStatistics(stats, currentDepth + 1);
                    }
                    break;
                case NodeType::Text:
                    stats.textNodeCount++;
                    if (auto text = std::dynamic_pointer_cast<XmlText>(child)) {
                        stats.totalSize += text->content().size();
                    }
                    break;
                case NodeType::Comment:
                    stats.commentCount++;
                    break;
                case NodeType::CData:
                    stats.cdataCount++;
                    break;
                case NodeType::ProcessingInstruction:
                    stats.piCount++;
                    break;
                default:
                    break;
            }
        }
    }
};

// ============================================================================
// XML Document
// ============================================================================

class XmlDocument {
private:
    std::string version_{"1.0"};
    std::string encoding_{"UTF-8"};
    bool standalone_{false};
    std::shared_ptr<XmlElement> root_;
    std::string doctype_;
    std::vector<std::shared_ptr<XmlProcessingInstruction>> processingInstructions_;

public:
    XmlDocument() = default;
    explicit XmlDocument(std::shared_ptr<XmlElement> root)
        : root_(std::move(root)) {}

    // Declaration properties
    void setVersion(std::string version) { version_ = std::move(version); }
    void setEncoding(std::string encoding) { encoding_ = std::move(encoding); }
    void setStandalone(bool standalone) { standalone_ = standalone; }
    void setDoctype(std::string doctype) { doctype_ = std::move(doctype); }

    [[nodiscard]] const std::string& version() const noexcept { return version_; }
    [[nodiscard]] const std::string& encoding() const noexcept { return encoding_; }
    [[nodiscard]] bool standalone() const noexcept { return standalone_; }
    [[nodiscard]] const std::string& doctype() const noexcept { return doctype_; }

    // Root element
    void setRoot(std::shared_ptr<XmlElement> root) { root_ = std::move(root); }
    [[nodiscard]] std::shared_ptr<XmlElement> root() const { return root_; }
    [[nodiscard]] bool hasRoot() const noexcept { return root_ != nullptr; }
    
    // Processing instructions
    void addProcessingInstruction(std::shared_ptr<XmlProcessingInstruction> pi) {
        processingInstructions_.push_back(std::move(pi));
    }
    
    [[nodiscard]] const std::vector<std::shared_ptr<XmlProcessingInstruction>>& 
    processingInstructions() const noexcept {
        return processingInstructions_;
    }
    
    // Alias for processingInstructions()
    [[nodiscard]] const std::vector<std::shared_ptr<XmlProcessingInstruction>>& 
    getProcessingInstructions() const noexcept {
        return processingInstructions_;
    }

    // Serialization
    [[nodiscard]] std::string toXmlString(bool pretty = true) const {
        std::ostringstream oss;
        
        // XML declaration
        oss << "<?xml version=\"" << version_ << "\" encoding=\"" << encoding_ << "\"";
        if (standalone_) {
            oss << " standalone=\"yes\"";
        }
        oss << "?>" << (pretty ? "\n" : "");
        
        // Processing instructions
        for (const auto& pi : processingInstructions_) {
            oss << pi->toXmlString(0) << (pretty ? "\n" : "");
        }
        
        // DOCTYPE
        if (!doctype_.empty()) {
            oss << doctype_ << (pretty ? "\n" : "");
        }

        // Root element
        if (root_) {
            if (pretty) {
                oss << root_->toXmlString(0);
            } else {
                oss << root_->toMinifiedXml();
            }
        }

        return oss.str();
    }
    
    [[nodiscard]] std::string toMinifiedXml() const {
        return toXmlString(false);
    }
    
    // Alias for toXmlString - provided for API compatibility
    [[nodiscard]] std::string serialize(bool pretty = true) const {
        return toXmlString(pretty);
    }

    // File operations
    [[nodiscard]] Result<void> saveToFile(const std::string& filename, bool pretty = true) const {
        std::ofstream file(filename, std::ios::binary);
        if (!file.is_open()) {
            return XmlError(ErrorCode::FileIOError, "Cannot open file for writing: " + filename);
        }

        file << toXmlString(pretty);
        
        if (file.fail()) {
            return XmlError(ErrorCode::FileIOError, "Error writing to file: " + filename);
        }

        return {};
    }

    // Static parsing methods
    [[nodiscard]] static Result<XmlDocument> loadFromFile(const std::string& filename);
    [[nodiscard]] static Result<XmlDocument> parse(const std::string& xmlContent);
    [[nodiscard]] static std::future<Result<XmlDocument>> parseAsync(const std::string& xmlContent);
    
    // XPath-style query
    [[nodiscard]] std::vector<std::shared_ptr<XmlElement>> query(const std::string& xpath) const;
    
    // Statistics
    [[nodiscard]] XmlElement::Statistics getStatistics() const {
        if (root_) {
            return root_->getStatistics();
        }
        return {};
    }
    
    // Clone
    [[nodiscard]] XmlDocument clone() const {
        XmlDocument cloned;
        cloned.version_ = version_;
        cloned.encoding_ = encoding_;
        cloned.standalone_ = standalone_;
        cloned.doctype_ = doctype_;
        
        for (const auto& pi : processingInstructions_) {
            cloned.processingInstructions_.push_back(
                std::static_pointer_cast<XmlProcessingInstruction>(pi->clone())
            );
        }
        
        if (root_) {
            cloned.root_ = std::static_pointer_cast<XmlElement>(root_->clone());
        }
        return cloned;
    }
    
    // Transform
    template<Transformer<XmlElement> F>
    void transform(F&& transformer) {
        if (root_) {
            root_->transform(std::forward<F>(transformer));
        }
    }
    
    // Comparison
    [[nodiscard]] bool equals(const XmlDocument& other) const {
        if (!root_ && !other.root_) return true;
        if (!root_ || !other.root_) return false;
        return root_->equals(*other.root_);
    }
    
    // ============================================================================
    // v4.2.8 Enhancements
    // ============================================================================
    
    // Check if document is empty (no root or empty root)
    [[nodiscard]] bool isEmpty() const noexcept {
        return !root_ || (!root_->hasChildren() && root_->attributes().empty());
    }
    
    // Clear the document (remove root and reset to defaults)
    void clear() {
        root_.reset();
        processingInstructions_.clear();
        doctype_.clear();
        version_ = "1.0";
        encoding_ = "UTF-8";
        standalone_ = false;
    }
    
    // Get total element count in document
    [[nodiscard]] size_t getElementCount() const {
        if (!root_) return 0;
        return root_->getStatistics().elementCount;
    }
    
    // Get total node count in document
    [[nodiscard]] size_t getTotalNodeCount() const {
        if (!root_) return 0;
        auto stats = root_->getStatistics();
        return stats.elementCount + stats.textNodeCount + stats.commentCount + 
               stats.cdataCount + stats.piCount;
    }
    
    // Get maximum depth of the document
    [[nodiscard]] size_t getMaxDepth() const {
        if (!root_) return 0;
        return root_->getStatistics().maxDepth;
    }
    
    // Find element by path (simplified XPath)
    [[nodiscard]] std::shared_ptr<XmlElement> getElementByPath(const std::string& path) const {
        if (!root_ || path.empty()) return nullptr;
        
        std::vector<std::string> parts;
        std::istringstream stream(path);
        std::string part;
        
        while (std::getline(stream, part, '/')) {
            if (!part.empty()) {
                parts.push_back(part);
            }
        }
        
        if (parts.empty()) return nullptr;
        
        // Check if first part matches root
        size_t startIndex = 0;
        if (parts[0] == root_->tag()) {
            startIndex = 1;
            if (parts.size() == 1) return root_;
        }
        
        std::shared_ptr<XmlElement> current = root_;
        for (size_t i = startIndex; i < parts.size(); ++i) {
            current = current->getFirstChildByTag(parts[i]);
            if (!current) return nullptr;
        }
        
        return current;
    }
    
    // Check if document contains an element with the given tag
    [[nodiscard]] bool containsElement(const std::string& tag) const {
        if (!root_) return false;
        if (root_->tag() == tag) return true;
        return root_->findRecursive(tag) != nullptr;
    }
};

// ============================================================================
// XML Builder - Enhanced Fluent Interface
// ============================================================================

class XmlBuilder {
private:
    std::shared_ptr<XmlElement> current_;
    std::vector<std::shared_ptr<XmlElement>> stack_;
    XmlDocument doc_;

public:
    explicit XmlBuilder(std::string rootTag, std::string ns = "") {
        current_ = std::make_shared<XmlElement>(std::move(rootTag), std::move(ns));
    }

    XmlBuilder& attr(const std::string& name, const std::string& value) {
        current_->setAttribute(name, value);
        return *this;
    }
    
    XmlBuilder& attrs(const std::map<std::string, std::string>& attributes) {
        for (const auto& [name, value] : attributes) {
            current_->setAttribute(name, value);
        }
        return *this;
    }

    XmlBuilder& text(const std::string& content) {
        current_->appendChild(std::make_shared<XmlText>(content));
        return *this;
    }

    XmlBuilder& comment(const std::string& content) {
        current_->appendChild(std::make_shared<XmlComment>(content));
        return *this;
    }
    
    XmlBuilder& cdata(const std::string& content) {
        current_->appendChild(std::make_shared<XmlCData>(content));
        return *this;
    }
    
    XmlBuilder& pi(const std::string& target, const std::string& data = "") {
        current_->appendChild(std::make_shared<XmlProcessingInstruction>(target, data));
        return *this;
    }

    XmlBuilder& begin(const std::string& tag, const std::string& ns = "") {
        auto newElement = std::make_shared<XmlElement>(tag, ns);
        current_->appendChild(newElement);
        stack_.push_back(current_);
        current_ = newElement;
        return *this;
    }

    XmlBuilder& end() {
        if (!stack_.empty()) {
            current_ = stack_.back();
            stack_.pop_back();
        }
        return *this;
    }
    
    XmlBuilder& element(const std::string& tag, const std::string& textContent) {
        begin(tag).text(textContent).end();
        return *this;
    }
    
    XmlBuilder& element(const std::string& tag, const std::map<std::string, std::string>& attributes) {
        begin(tag).attrs(attributes).end();
        return *this;
    }
    
    XmlBuilder& element(const std::string& tag, const std::string& textContent, 
                        const std::map<std::string, std::string>& attributes) {
        begin(tag).attrs(attributes).text(textContent).end();
        return *this;
    }
    
    XmlBuilder& addChild(std::shared_ptr<XmlElement> child) {
        current_->appendChild(std::move(child));
        return *this;
    }

    [[nodiscard]] std::shared_ptr<XmlElement> build() {
        while (!stack_.empty()) {
            end();
        }
        return current_;
    }

    [[nodiscard]] XmlDocument buildDocument() {
        return XmlDocument(build());
    }
    
    [[nodiscard]] std::string buildString(bool pretty = true) {
        return buildDocument().toXmlString(pretty);
    }
};

// ============================================================================
// XPath Query Engine
// ============================================================================

namespace xpath {

enum class Axis {
    Child,
    Descendant,
    DescendantOrSelf,
    Parent,
    Ancestor,
    AncestorOrSelf,
    Self,
    Following,
    FollowingSibling,
    Preceding,
    PrecedingSibling
};

enum class PredicateOp {
    Equals,
    NotEquals,
    Contains,
    StartsWith,
    EndsWith,
    LessThan,
    GreaterThan,
    LessOrEqual,
    GreaterOrEqual,
    Exists
};

struct Predicate {
    std::string attribute;
    PredicateOp op{PredicateOp::Equals};
    std::string value;
    bool isNumeric{false};
};

struct QueryPart {
    Axis axis{Axis::Child};
    std::string tag;
    std::vector<Predicate> predicates;
    size_t position{0}; // 0 = no position filter
};

class XPathParser {
public:
    [[nodiscard]] static std::vector<QueryPart> parse(const std::string& xpath) {
        std::vector<QueryPart> parts;
        size_t pos = 0;
        
        while (pos < xpath.size()) {
            QueryPart part;
            
            // Check for axis
            if (pos < xpath.size() - 1 && xpath[pos] == '/' && xpath[pos+1] == '/') {
                part.axis = Axis::Descendant;
                pos += 2;
            } else if (xpath[pos] == '/') {
                part.axis = Axis::Child;
                pos++;
            } else if (xpath[pos] == '.') {
                if (pos + 1 < xpath.size() && xpath[pos+1] == '.') {
                    part.axis = Axis::Parent;
                    pos += 2;
                } else {
                    part.axis = Axis::Self;
                    pos++;
                }
            }
            
            // Parse tag name
            size_t tagStart = pos;
            while (pos < xpath.size() && xpath[pos] != '/' && xpath[pos] != '[' && xpath[pos] != ' ') {
                pos++;
            }
            part.tag = xpath.substr(tagStart, pos - tagStart);
            
            // Parse predicates
            while (pos < xpath.size() && xpath[pos] == '[') {
                pos++; // skip [
                Predicate pred;
                
                // Skip whitespace
                while (pos < xpath.size() && xpath[pos] == ' ') pos++;
                
                // Check for position predicate
                if (pos < xpath.size() && std::isdigit(static_cast<unsigned char>(xpath[pos]))) {
                    size_t numStart = pos;
                    while (pos < xpath.size() && std::isdigit(static_cast<unsigned char>(xpath[pos]))) {
                        pos++;
                    }
                    part.position = std::stoul(xpath.substr(numStart, pos - numStart));
                } else if (xpath[pos] == '@') {
                    pos++; // skip @
                    
                    // Parse attribute name
                    size_t attrStart = pos;
                    while (pos < xpath.size() && xpath[pos] != '=' && xpath[pos] != ']' && 
                           xpath[pos] != '!' && xpath[pos] != '<' && xpath[pos] != '>') {
                        pos++;
                    }
                    pred.attribute = xpath.substr(attrStart, pos - attrStart);
                    
                    // Check for operator
                    if (pos < xpath.size()) {
                        if (xpath[pos] == '=') {
                            pred.op = PredicateOp::Equals;
                            pos++;
                        } else if (pos + 1 < xpath.size() && xpath[pos] == '!' && xpath[pos+1] == '=') {
                            pred.op = PredicateOp::NotEquals;
                            pos += 2;
                        } else if (pos + 1 < xpath.size() && xpath[pos] == '<' && xpath[pos+1] == '=') {
                            pred.op = PredicateOp::LessOrEqual;
                            pred.isNumeric = true;
                            pos += 2;
                        } else if (pos + 1 < xpath.size() && xpath[pos] == '>' && xpath[pos+1] == '=') {
                            pred.op = PredicateOp::GreaterOrEqual;
                            pred.isNumeric = true;
                            pos += 2;
                        } else if (xpath[pos] == '<') {
                            pred.op = PredicateOp::LessThan;
                            pred.isNumeric = true;
                            pos++;
                        } else if (xpath[pos] == '>') {
                            pred.op = PredicateOp::GreaterThan;
                            pred.isNumeric = true;
                            pos++;
                        } else if (xpath[pos] == ']') {
                            pred.op = PredicateOp::Exists;
                        }
                        
                        // Parse value if there's an operator
                        if (pred.op != PredicateOp::Exists && pos < xpath.size()) {
                            char quote = xpath[pos];
                            if (quote == '"' || quote == '\'') {
                                pos++; // skip opening quote
                                size_t valueStart = pos;
                                while (pos < xpath.size() && xpath[pos] != quote) {
                                    pos++;
                                }
                                pred.value = xpath.substr(valueStart, pos - valueStart);
                                pos++; // skip closing quote
                            } else {
                                // Unquoted value (probably numeric)
                                size_t valueStart = pos;
                                while (pos < xpath.size() && xpath[pos] != ']') {
                                    pos++;
                                }
                                pred.value = xpath.substr(valueStart, pos - valueStart);
                            }
                        }
                    }
                    
                    part.predicates.push_back(pred);
                }
                
                // Skip to end of predicate
                while (pos < xpath.size() && xpath[pos] != ']') {
                    pos++;
                }
                if (pos < xpath.size()) pos++; // skip ]
            }
            
            if (!part.tag.empty() || part.axis == Axis::Parent || part.axis == Axis::Self) {
                parts.push_back(part);
            }
        }
        
        return parts;
    }
};

class QueryExecutor {
public:
    [[nodiscard]] static std::vector<std::shared_ptr<XmlElement>> execute(
        const std::shared_ptr<XmlElement>& root,
        const std::vector<QueryPart>& query) {
        
        if (query.empty() || !root) {
            return {};
        }
        
        std::vector<std::shared_ptr<XmlElement>> current{root};
        bool isFirstPart = true;
        
        for (const auto& part : query) {
            std::vector<std::shared_ptr<XmlElement>> next;
            
            for (const auto& elem : current) {
                std::vector<std::shared_ptr<XmlElement>> matches;
                
                switch (part.axis) {
                    case Axis::Child:
                        // For the first part of an absolute path (e.g., /root/...),
                        // check if the current element matches the tag name first
                        if (isFirstPart && matchesTag(elem, part.tag) && matchesPredicates(elem, part.predicates)) {
                            matches.push_back(elem);
                        } else if (!isFirstPart) {
                            findChildren(elem, part, matches);
                        } else {
                            // First part didn't match root - try children anyway for relative paths
                            findChildren(elem, part, matches);
                        }
                        break;
                    case Axis::Descendant:
                        findDescendants(elem, part, matches);
                        break;
                    case Axis::DescendantOrSelf:
                        if (matchesTag(elem, part.tag) && matchesPredicates(elem, part.predicates)) {
                            matches.push_back(elem);
                        }
                        findDescendants(elem, part, matches);
                        break;
                    case Axis::Self:
                        if (matchesTag(elem, part.tag) && matchesPredicates(elem, part.predicates)) {
                            matches.push_back(elem);
                        }
                        break;
                    case Axis::Parent:
                        if (auto parent = std::dynamic_pointer_cast<XmlElement>(elem->getParent())) {
                            if (matchesTag(parent, part.tag) && matchesPredicates(parent, part.predicates)) {
                                matches.push_back(parent);
                            }
                        }
                        break;
                    default:
                        findChildren(elem, part, matches);
                        break;
                }
                
                // Apply position filter
                if (part.position > 0 && part.position <= matches.size()) {
                    next.push_back(matches[part.position - 1]);
                } else if (part.position == 0) {
                    next.insert(next.end(), matches.begin(), matches.end());
                }
            }
            
            current = std::move(next);
            isFirstPart = false;
        }
        
        return current;
    }

private:
    static bool matchesTag(const std::shared_ptr<XmlElement>& elem, const std::string& tag) {
        return tag.empty() || tag == "*" || elem->tag() == tag;
    }
    
    static void findChildren(
        const std::shared_ptr<XmlElement>& elem,
        const QueryPart& part,
        std::vector<std::shared_ptr<XmlElement>>& results) {
        
        for (const auto& child : elem->children()) {
            if (auto childElem = std::dynamic_pointer_cast<XmlElement>(child)) {
                if (matchesTag(childElem, part.tag) && matchesPredicates(childElem, part.predicates)) {
                    results.push_back(childElem);
                }
            }
        }
    }
    
    static void findDescendants(
        const std::shared_ptr<XmlElement>& elem,
        const QueryPart& part,
        std::vector<std::shared_ptr<XmlElement>>& results) {
        
        for (const auto& child : elem->children()) {
            if (auto childElem = std::dynamic_pointer_cast<XmlElement>(child)) {
                if (matchesTag(childElem, part.tag) && matchesPredicates(childElem, part.predicates)) {
                    results.push_back(childElem);
                }
                findDescendants(childElem, part, results);
            }
        }
    }
    
    static bool matchesPredicates(
        const std::shared_ptr<XmlElement>& elem,
        const std::vector<Predicate>& predicates) {
        
        for (const auto& pred : predicates) {
            auto attrValue = elem->getAttribute(pred.attribute);
            
            switch (pred.op) {
                case PredicateOp::Exists:
                    if (!attrValue) return false;
                    break;
                case PredicateOp::Equals:
                    if (!attrValue || *attrValue != pred.value) return false;
                    break;
                case PredicateOp::NotEquals:
                    if (attrValue && *attrValue == pred.value) return false;
                    break;
                case PredicateOp::Contains:
                    if (!attrValue || attrValue->find(pred.value) == std::string::npos) return false;
                    break;
                case PredicateOp::StartsWith:
                    if (!attrValue || !attrValue->starts_with(pred.value)) return false;
                    break;
                case PredicateOp::EndsWith:
                    if (!attrValue || !attrValue->ends_with(pred.value)) return false;
                    break;
                case PredicateOp::LessThan:
                case PredicateOp::GreaterThan:
                case PredicateOp::LessOrEqual:
                case PredicateOp::GreaterOrEqual:
                    if (!attrValue) return false;
                    try {
                        double attrNum = std::stod(*attrValue);
                        double predNum = std::stod(pred.value);
                        switch (pred.op) {
                            case PredicateOp::LessThan:      if (!(attrNum < predNum)) return false; break;
                            case PredicateOp::GreaterThan:   if (!(attrNum > predNum)) return false; break;
                            case PredicateOp::LessOrEqual:   if (!(attrNum <= predNum)) return false; break;
                            case PredicateOp::GreaterOrEqual: if (!(attrNum >= predNum)) return false; break;
                            default: break;
                        }
                    } catch (...) {
                        return false;
                    }
                    break;
            }
        }
        return true;
    }
};

} // namespace xpath

// Implementation of XmlDocument::query
inline std::vector<std::shared_ptr<XmlElement>> XmlDocument::query(const std::string& xpathQuery) const {
    if (!root_) return {};
    
    auto queryParts = xpath::XPathParser::parse(xpathQuery);
    return xpath::QueryExecutor::execute(root_, queryParts);
}

// ============================================================================
// Async parsing implementation
// ============================================================================

inline std::future<Result<XmlDocument>> XmlDocument::parseAsync(const std::string& xmlContent) {
    return std::async(std::launch::async, [xmlContent]() {
        return XmlDocument::parse(xmlContent);
    });
}

// ============================================================================
// SAX-Style Streaming Parser
// ============================================================================

namespace stream {

enum class EventType {
    StartDocument,
    EndDocument,
    StartElement,
    EndElement,
    Characters,
    CData,
    Comment,
    ProcessingInstruction,
    Error
};

struct Event {
    EventType type{EventType::Error};
    std::string name{};
    std::string value{};
    std::map<std::string, std::string> attributes{};
    size_t line{0};
    size_t column{0};
};

class XmlStreamReader {
public:
    using EventCallback = std::function<bool(const Event&)>;
    
private:
    std::string_view input_;
    size_t pos_{0};
    size_t line_{1};
    size_t column_{1};
    size_t depth_{0};
    std::vector<EventCallback> handlers_;
    bool stopRequested_{false};
    
public:
    explicit XmlStreamReader(std::string_view input) : input_(input) {}
    
    void addHandler(EventCallback handler) {
        handlers_.push_back(std::move(handler));
    }
    
    void onStartElement(std::function<void(const std::string&, const std::map<std::string, std::string>&)> handler) {
        addHandler([handler = std::move(handler)](const Event& e) {
            if (e.type == EventType::StartElement) {
                handler(e.name, e.attributes);
            }
            return true;
        });
    }
    
    void onEndElement(std::function<void(const std::string&)> handler) {
        addHandler([handler = std::move(handler)](const Event& e) {
            if (e.type == EventType::EndElement) {
                handler(e.name);
            }
            return true;
        });
    }
    
    void onCharacters(std::function<void(const std::string&)> handler) {
        addHandler([handler = std::move(handler)](const Event& e) {
            if (e.type == EventType::Characters) {
                handler(e.value);
            }
            return true;
        });
    }
    
    void stop() {
        stopRequested_ = true;
    }
    
    Result<void> parse() {
        Event startDoc{EventType::StartDocument};
        startDoc.line = line_;
        startDoc.column = column_;
        if (!fireEvent(startDoc)) return {};
        
        skipWhitespace();
        
        // Parse XML declaration if present
        if (peekString(5) == "<?xml") {
            auto result = parseDeclaration();
            if (!result) return result.error();
        }
        
        // Main parsing loop
        while (pos_ < input_.size() && !stopRequested_) {
            skipWhitespace();
            
            if (pos_ >= input_.size()) break;
            
            if (peek() == '<') {
                if (peekString(4) == "<!--") {
                    auto result = parseComment();
                    if (!result) return result.error();
                } else if (peekString(9) == "<![CDATA[") {
                    auto result = parseCData();
                    if (!result) return result.error();
                } else if (peekString(2) == "<?") {
                    auto result = parsePI();
                    if (!result) return result.error();
                } else if (peekString(2) == "</") {
                    auto result = parseEndElement();
                    if (!result) return result.error();
                } else if (peekString(9) == "<!DOCTYPE") {
                    auto result = parseDoctype();
                    if (!result) return result.error();
                } else {
                    auto result = parseStartElement();
                    if (!result) return result.error();
                }
            } else {
                auto result = parseText();
                if (!result) return result.error();
            }
        }
        
        Event endDoc{EventType::EndDocument};
        endDoc.line = line_;
        endDoc.column = column_;
        fireEvent(endDoc);
        
        return {};
    }
    
private:
    char peek(size_t offset = 0) const {
        if (pos_ + offset >= input_.size()) return '\0';
        return input_[pos_ + offset];
    }
    
    std::string_view peekString(size_t count) const {
        if (pos_ + count > input_.size()) return "";
        return input_.substr(pos_, count);
    }
    
    char advance() {
        if (pos_ >= input_.size()) return '\0';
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
    
    bool fireEvent(const Event& event) {
        for (const auto& handler : handlers_) {
            if (!handler(event)) {
                stopRequested_ = true;
                return false;
            }
        }
        return true;
    }
    
    Result<void> parseDeclaration() {
        while (pos_ < input_.size() && peekString(2) != "?>") {
            advance();
        }
        if (pos_ < input_.size()) {
            advance(); advance(); // Skip ?>
        }
        return {};
    }
    
    Result<void> parseDoctype() {
        while (pos_ < input_.size() && peek() != '>') {
            advance();
        }
        if (pos_ < input_.size()) advance(); // Skip >
        return {};
    }
    
    Result<void> parseStartElement() {
        advance(); // Skip <
        
        Event event{EventType::StartElement};
        event.line = line_;
        event.column = column_;
        
        // Parse tag name
        while (pos_ < input_.size() && !std::isspace(static_cast<unsigned char>(peek())) && 
               peek() != '>' && peek() != '/') {
            event.name += advance();
        }
        
        skipWhitespace();
        
        // Parse attributes
        while (pos_ < input_.size() && peek() != '>' && peek() != '/') {
            std::string attrName;
            while (pos_ < input_.size() && peek() != '=' && !std::isspace(static_cast<unsigned char>(peek()))) {
                attrName += advance();
            }
            
            skipWhitespace();
            if (peek() == '=') {
                advance(); // Skip =
                skipWhitespace();
                
                char quote = advance();
                std::string attrValue;
                while (pos_ < input_.size() && peek() != quote) {
                    attrValue += advance();
                }
                if (pos_ < input_.size()) advance(); // Skip closing quote
                
                event.attributes[attrName] = unescapeXml(attrValue);
            }
            
            skipWhitespace();
        }
        
        bool selfClosing = false;
        if (peek() == '/') {
            selfClosing = true;
            advance();
        }
        
        if (peek() == '>') advance();
        
        depth_++;
        if (!fireEvent(event)) return {};
        
        if (selfClosing) {
            Event endEvent{EventType::EndElement};
            endEvent.name = event.name;
            endEvent.line = line_;
            endEvent.column = column_;
            depth_--;
            if (!fireEvent(endEvent)) return {};
        }
        
        return {};
    }
    
    Result<void> parseEndElement() {
        advance(); advance(); // Skip </
        
        Event event{EventType::EndElement};
        event.line = line_;
        event.column = column_;
        
        while (pos_ < input_.size() && peek() != '>') {
            event.name += advance();
        }
        
        if (pos_ < input_.size()) advance(); // Skip >
        
        depth_--;
        if (!fireEvent(event)) return {};
        
        return {};
    }
    
    Result<void> parseText() {
        Event event{EventType::Characters};
        event.line = line_;
        event.column = column_;
        
        while (pos_ < input_.size() && peek() != '<') {
            event.value += advance();
        }
        
        event.value = trim(event.value);
        if (!event.value.empty()) {
            event.value = unescapeXml(event.value);
            if (!fireEvent(event)) return {};
        }
        
        return {};
    }
    
    Result<void> parseComment() {
        for (int i = 0; i < 4; i++) advance(); // Skip <!--
        
        Event event{EventType::Comment};
        event.line = line_;
        event.column = column_;
        
        while (pos_ < input_.size() && peekString(3) != "-->") {
            event.value += advance();
        }
        
        for (int i = 0; i < 3; i++) if (pos_ < input_.size()) advance(); // Skip -->
        
        if (!fireEvent(event)) return {};
        
        return {};
    }
    
    Result<void> parseCData() {
        for (int i = 0; i < 9; i++) advance(); // Skip <![CDATA[
        
        Event event{EventType::CData};
        event.line = line_;
        event.column = column_;
        
        while (pos_ < input_.size() && peekString(3) != "]]>") {
            event.value += advance();
        }
        
        for (int i = 0; i < 3; i++) if (pos_ < input_.size()) advance(); // Skip ]]>
        
        if (!fireEvent(event)) return {};
        
        return {};
    }
    
    Result<void> parsePI() {
        advance(); advance(); // Skip <?
        
        Event event{EventType::ProcessingInstruction};
        event.line = line_;
        event.column = column_;
        
        // Parse target
        while (pos_ < input_.size() && !std::isspace(static_cast<unsigned char>(peek())) && 
               peekString(2) != "?>") {
            event.name += advance();
        }
        
        skipWhitespace();
        
        // Parse data
        while (pos_ < input_.size() && peekString(2) != "?>") {
            event.value += advance();
        }
        
        for (int i = 0; i < 2; i++) if (pos_ < input_.size()) advance(); // Skip ?>
        
        if (!fireEvent(event)) return {};
        
        return {};
    }
};

} // namespace stream

// ============================================================================
// XML Validation Framework
// ============================================================================

namespace validation {

enum class DataType {
    String,
    Integer,
    Float,
    Boolean,
    Date,
    DateTime,
    Uri,
    Any
};

struct AttributeRule {
    std::string name{};
    DataType type{DataType::String};
    bool required{false};
    std::string defaultValue{};
    std::string pattern{};
    std::optional<std::string> minValue{};
    std::optional<std::string> maxValue{};
};

struct ElementRule {
    std::string name{};
    std::vector<AttributeRule> attributes{};
    std::vector<std::string> requiredChildren{};
    std::vector<std::string> optionalChildren{};
    size_t minOccurs{0};
    size_t maxOccurs{SIZE_MAX};
    bool allowText{true};
    bool allowAnyChild{false};
};

class XmlSchema {
private:
    std::map<std::string, ElementRule> rules_;
    std::string rootElement_;
    
public:
    XmlSchema& setRootElement(const std::string& name) {
        rootElement_ = name;
        return *this;
    }
    
    XmlSchema& defineElement(const std::string& name) {
        ElementRule rule;
        rule.name = name;
        rules_[name] = rule;
        return *this;
    }
    
    XmlSchema& requireAttribute(const std::string& elementName, const std::string& attrName, 
                                DataType type = DataType::String) {
        if (rules_.contains(elementName)) {
            AttributeRule attr;
            attr.name = attrName;
            attr.type = type;
            attr.required = true;
            rules_[elementName].attributes.push_back(attr);
        }
        return *this;
    }
    
    XmlSchema& optionalAttribute(const std::string& elementName, const std::string& attrName,
                                  DataType type = DataType::String, const std::string& defaultVal = "") {
        if (rules_.contains(elementName)) {
            AttributeRule attr;
            attr.name = attrName;
            attr.type = type;
            attr.required = false;
            attr.defaultValue = defaultVal;
            rules_[elementName].attributes.push_back(attr);
        }
        return *this;
    }
    
    XmlSchema& requireChild(const std::string& parentName, const std::string& childName) {
        if (rules_.contains(parentName)) {
            rules_[parentName].requiredChildren.push_back(childName);
        }
        return *this;
    }
    
    XmlSchema& optionalChild(const std::string& parentName, const std::string& childName) {
        if (rules_.contains(parentName)) {
            rules_[parentName].optionalChildren.push_back(childName);
        }
        return *this;
    }
    
    XmlSchema& setOccurrences(const std::string& elementName, size_t minOccurs, size_t maxOccurs) {
        if (rules_.contains(elementName)) {
            rules_[elementName].minOccurs = minOccurs;
            rules_[elementName].maxOccurs = maxOccurs;
        }
        return *this;
    }
    
    struct ValidationResult {
        bool valid{true};
        std::vector<XmlError> errors;
        std::vector<XmlError> warnings;
        
        void addError(const std::string& message, size_t line = 0, size_t col = 0) {
            valid = false;
            errors.emplace_back(ErrorCode::ValidationError, message, line, col);
        }
        
        void addWarning(const std::string& message, size_t line = 0, size_t col = 0) {
            warnings.emplace_back(ErrorCode::ValidationError, Severity::Warning, message, line, col);
        }
    };
    
    [[nodiscard]] ValidationResult validate(const XmlDocument& doc) const {
        ValidationResult result;
        
        if (!doc.hasRoot()) {
            result.addError("Document has no root element");
            return result;
        }
        
        if (!rootElement_.empty() && doc.root()->tag() != rootElement_) {
            result.addError("Expected root element '" + rootElement_ + "', got '" + doc.root()->tag() + "'");
        }
        
        validateElement(doc.root(), result);
        
        return result;
    }
    
private:
    void validateElement(const std::shared_ptr<XmlElement>& elem, ValidationResult& result) const {
        auto ruleIt = rules_.find(elem->tag());
        
        if (ruleIt != rules_.end()) {
            const auto& rule = ruleIt->second;
            
            // Validate attributes
            for (const auto& attrRule : rule.attributes) {
                auto attrValue = elem->getAttribute(attrRule.name);
                
                if (attrRule.required && !attrValue) {
                    result.addError("Missing required attribute '" + attrRule.name + 
                                  "' on element '" + elem->tag() + "'");
                }
                
                if (attrValue) {
                    // Validate type
                    if (!validateType(*attrValue, attrRule.type)) {
                        result.addError("Attribute '" + attrRule.name + "' has invalid type");
                    }
                }
            }
            
            // Validate required children
            for (const auto& requiredChild : rule.requiredChildren) {
                if (!elem->getFirstChildByTag(requiredChild)) {
                    result.addError("Missing required child element '" + requiredChild +
                                  "' in element '" + elem->tag() + "'");
                }
            }
        }
        
        // Recursively validate children
        for (const auto& child : elem->children()) {
            if (auto childElem = std::dynamic_pointer_cast<XmlElement>(child)) {
                validateElement(childElem, result);
            }
        }
    }
    
    [[nodiscard]] bool validateType(const std::string& value, DataType type) const {
        switch (type) {
            case DataType::String:
                return true;
            case DataType::Integer:
                try {
                    std::stoll(value);
                    return true;
                } catch (...) {
                    return false;
                }
            case DataType::Float:
                try {
                    std::stod(value);
                    return true;
                } catch (...) {
                    return false;
                }
            case DataType::Boolean:
                return value == "true" || value == "false" || value == "0" || value == "1";
            case DataType::Any:
                return true;
            default:
                return true;
        }
    }
};

} // namespace validation

// ============================================================================
// XML Transformation
// ============================================================================

namespace transform {

class XmlTransformer {
public:
    using ElementHandler = std::function<void(XmlElement&)>;
    using TextHandler = std::function<std::string(const std::string&)>;
    
private:
    std::map<std::string, ElementHandler> elementHandlers_;
    TextHandler textHandler_;
    bool removeComments_{false};
    bool removeProcessingInstructions_{false};
    
public:
    XmlTransformer& onElement(const std::string& tag, ElementHandler handler) {
        elementHandlers_[tag] = std::move(handler);
        return *this;
    }
    
    XmlTransformer& onAllElements(ElementHandler handler) {
        elementHandlers_["*"] = std::move(handler);
        return *this;
    }
    
    XmlTransformer& onText(TextHandler handler) {
        textHandler_ = std::move(handler);
        return *this;
    }
    
    XmlTransformer& removeComments(bool remove = true) {
        removeComments_ = remove;
        return *this;
    }
    
    XmlTransformer& removeProcessingInstructions(bool remove = true) {
        removeProcessingInstructions_ = remove;
        return *this;
    }
    
    void apply(XmlDocument& doc) const {
        if (doc.hasRoot()) {
            applyToElement(doc.root());
        }
    }
    
    [[nodiscard]] XmlDocument transform(const XmlDocument& doc) const {
        XmlDocument result = doc.clone();
        apply(result);
        return result;
    }
    
private:
    void applyToElement(std::shared_ptr<XmlElement> elem) const {
        // Apply handlers
        auto it = elementHandlers_.find(elem->tag());
        if (it != elementHandlers_.end()) {
            it->second(*elem);
        }
        
        auto allIt = elementHandlers_.find("*");
        if (allIt != elementHandlers_.end()) {
            allIt->second(*elem);
        }
        
        // Process children
        std::vector<std::shared_ptr<XmlNode>> toRemove;
        for (const auto& child : elem->children()) {
            if (removeComments_ && child->type() == NodeType::Comment) {
                toRemove.push_back(child);
            } else if (removeProcessingInstructions_ && child->type() == NodeType::ProcessingInstruction) {
                toRemove.push_back(child);
            } else if (auto childElem = std::dynamic_pointer_cast<XmlElement>(child)) {
                applyToElement(childElem);
            } else if (auto textNode = std::dynamic_pointer_cast<XmlText>(child)) {
                if (textHandler_) {
                    textNode->setContent(textHandler_(textNode->content()));
                }
            }
        }
        
        for (const auto& node : toRemove) {
            elem->removeChild(node);
        }
    }
};

} // namespace transform

// ============================================================================
// XML Diff and Merge
// ============================================================================

namespace diff {

enum class ChangeType {
    None,
    Added,
    Removed,
    Modified,
    Moved
};

struct Change {
    ChangeType type{ChangeType::None};
    std::string path{};
    std::string oldValue{};
    std::string newValue{};
    std::shared_ptr<XmlNode> node{nullptr};
};

class XmlDiff {
public:
    [[nodiscard]] static std::vector<Change> compare(const XmlDocument& doc1, const XmlDocument& doc2) {
        std::vector<Change> changes;
        
        if (!doc1.hasRoot() && !doc2.hasRoot()) {
            return changes;
        }
        
        if (!doc1.hasRoot()) {
            Change c;
            c.type = ChangeType::Added;
            c.path = "/";
            c.newValue = doc2.root()->tag();
            c.node = doc2.root();
            changes.push_back(c);
            return changes;
        }
        
        if (!doc2.hasRoot()) {
            Change c;
            c.type = ChangeType::Removed;
            c.path = "/";
            c.oldValue = doc1.root()->tag();
            c.node = doc1.root();
            changes.push_back(c);
            return changes;
        }
        
        compareElements(doc1.root(), doc2.root(), "/", changes);
        
        return changes;
    }
    
private:
    static void compareElements(const std::shared_ptr<XmlElement>& elem1,
                                const std::shared_ptr<XmlElement>& elem2,
                                const std::string& path,
                                std::vector<Change>& changes) {
        std::string currentPath = path + elem1->tag();
        
        // Compare tag names
        if (elem1->tag() != elem2->tag()) {
            Change c;
            c.type = ChangeType::Modified;
            c.path = currentPath;
            c.oldValue = elem1->tag();
            c.newValue = elem2->tag();
            changes.push_back(c);
        }
        
        // Compare attributes
        for (const auto& [name, value] : elem1->attributes()) {
            auto attr2 = elem2->getAttribute(name);
            if (!attr2) {
                Change c;
                c.type = ChangeType::Removed;
                c.path = currentPath + "/@" + name;
                c.oldValue = value;
                changes.push_back(c);
            } else if (*attr2 != value) {
                Change c;
                c.type = ChangeType::Modified;
                c.path = currentPath + "/@" + name;
                c.oldValue = value;
                c.newValue = *attr2;
                changes.push_back(c);
            }
        }
        
        for (const auto& [name, value] : elem2->attributes()) {
            if (!elem1->hasAttribute(name)) {
                Change c;
                c.type = ChangeType::Added;
                c.path = currentPath + "/@" + name;
                c.newValue = value;
                changes.push_back(c);
            }
        }
        
        // Compare text content
        std::string text1 = elem1->getText();
        std::string text2 = elem2->getText();
        if (text1 != text2) {
            Change c;
            c.type = ChangeType::Modified;
            c.path = currentPath + "/text()";
            c.oldValue = text1;
            c.newValue = text2;
            changes.push_back(c);
        }
        
        // Compare children (simplified - doesn't handle reordering)
        auto children1 = elem1->getElementsByTag("*");
        auto children2 = elem2->getElementsByTag("*");
        
        std::map<std::string, std::vector<std::shared_ptr<XmlElement>>> childMap1;
        std::map<std::string, std::vector<std::shared_ptr<XmlElement>>> childMap2;
        
        for (const auto& child : elem1->children()) {
            if (auto childElem = std::dynamic_pointer_cast<XmlElement>(child)) {
                childMap1[childElem->tag()].push_back(childElem);
            }
        }
        
        for (const auto& child : elem2->children()) {
            if (auto childElem = std::dynamic_pointer_cast<XmlElement>(child)) {
                childMap2[childElem->tag()].push_back(childElem);
            }
        }
        
        // Check for removed and modified children
        for (auto& [tag, children] : childMap1) {
            auto it = childMap2.find(tag);
            if (it == childMap2.end()) {
                for (const auto& child : children) {
                    Change c{ChangeType::Removed, currentPath + "/" + tag, "", "", child};
                    changes.push_back(c);
                }
            } else {
                size_t minCount = std::min(children.size(), it->second.size());
                for (size_t i = 0; i < minCount; ++i) {
                    compareElements(children[i], it->second[i], currentPath + "/", changes);
                }
                
                for (size_t i = minCount; i < children.size(); ++i) {
                    Change c{ChangeType::Removed, currentPath + "/" + tag, "", "", children[i]};
                    changes.push_back(c);
                }
                
                for (size_t i = minCount; i < it->second.size(); ++i) {
                    Change c{ChangeType::Added, currentPath + "/" + tag, "", "", it->second[i]};
                    changes.push_back(c);
                }
            }
        }
        
        // Check for added children
        for (auto& [tag, children] : childMap2) {
            if (!childMap1.contains(tag)) {
                for (const auto& child : children) {
                    Change c{ChangeType::Added, currentPath + "/" + tag, "", "", child};
                    changes.push_back(c);
                }
            }
        }
    }
};

enum class MergeStrategy {
    PreferFirst,
    PreferSecond,
    Combine,
    Error
};

class XmlMerger {
public:
    [[nodiscard]] static Result<XmlDocument> merge(const XmlDocument& doc1, 
                                                    const XmlDocument& doc2,
                                                    MergeStrategy strategy = MergeStrategy::PreferSecond) {
        if (!doc1.hasRoot()) return doc2.clone();
        if (!doc2.hasRoot()) return doc1.clone();
        
        XmlDocument result = doc1.clone();
        
        auto mergeResult = mergeElements(result.root(), doc2.root(), strategy);
        if (!mergeResult) {
            return mergeResult.error();
        }
        
        return result;
    }
    
private:
    static Result<void> mergeElements(std::shared_ptr<XmlElement> target,
                                       const std::shared_ptr<XmlElement>& source,
                                       MergeStrategy strategy) {
        // Merge attributes
        for (const auto& [name, value] : source->attributes()) {
            if (target->hasAttribute(name)) {
                switch (strategy) {
                    case MergeStrategy::PreferSecond:
                        target->setAttribute(name, value);
                        break;
                    case MergeStrategy::Combine:
                        target->setAttribute(name, target->getAttributeOr(name, "") + ";" + value);
                        break;
                    case MergeStrategy::Error:
                        return XmlError(ErrorCode::MergeConflict, 
                                       "Attribute conflict: " + name);
                    case MergeStrategy::PreferFirst:
                    default:
                        break;
                }
            } else {
                target->setAttribute(name, value);
            }
        }
        
        // Merge children
        for (const auto& sourceChild : source->children()) {
            if (auto sourceElem = std::dynamic_pointer_cast<XmlElement>(sourceChild)) {
                auto existingChild = target->getFirstChildByTag(sourceElem->tag());
                
                if (existingChild) {
                    auto result = mergeElements(existingChild, sourceElem, strategy);
                    if (!result) return result.error();
                } else {
                    target->appendChild(sourceElem->clone());
                }
            }
        }
        
        return {};
    }
};

} // namespace diff

// ============================================================================
// JSON Conversion
// ============================================================================

namespace json {

class XmlToJson {
public:
    struct Options {
        bool prettyPrint{true};
        size_t indentSize{2};
        bool includeDeclaration{false};
        bool attributePrefix{true};
        std::string attributePrefixChar{"@"};
        std::string textNodeKey{"#text"};
        bool arrayWrapSingleChild{false};
        
        Options() = default;
    };
    
    [[nodiscard]] static std::string convert(const XmlDocument& doc) {
        return convert(doc, Options{});
    }
    
    [[nodiscard]] static std::string convert(const XmlDocument& doc, const Options& opts) {
        std::ostringstream oss;
        
        if (opts.includeDeclaration) {
            oss << "{" << nl(opts) << ind(opts, 1) << "\"?xml\": {" << nl(opts);
            oss << ind(opts, 2) << "\"@version\": \"" << doc.version() << "\"," << nl(opts);
            oss << ind(opts, 2) << "\"@encoding\": \"" << doc.encoding() << "\"" << nl(opts);
            oss << ind(opts, 1) << "}," << nl(opts);
            
            if (doc.hasRoot()) {
                oss << ind(opts, 1) << "\"" << doc.root()->tag() << "\": ";
                elementToJson(doc.root(), oss, opts, 1);
            }
            
            oss << nl(opts) << "}";
        } else if (doc.hasRoot()) {
            oss << "{" << nl(opts);
            oss << ind(opts, 1) << "\"" << doc.root()->tag() << "\": ";
            elementToJson(doc.root(), oss, opts, 1);
            oss << nl(opts) << "}";
        } else {
            oss << "{}";
        }
        
        return oss.str();
    }
    
private:
    static std::string nl(const Options& opts) {
        return opts.prettyPrint ? "\n" : "";
    }
    
    static std::string ind(const Options& opts, size_t level) {
        return opts.prettyPrint ? std::string(level * opts.indentSize, ' ') : "";
    }
    
    static std::string escapeJson(const std::string& str) {
        std::string result;
        result.reserve(str.size());
        
        for (char c : str) {
            switch (c) {
                case '"':  result += "\\\""; break;
                case '\\': result += "\\\\"; break;
                case '\b': result += "\\b"; break;
                case '\f': result += "\\f"; break;
                case '\n': result += "\\n"; break;
                case '\r': result += "\\r"; break;
                case '\t': result += "\\t"; break;
                default:
                    if (static_cast<unsigned char>(c) < 0x20) {
                        char buf[8];
                        std::snprintf(buf, sizeof(buf), "\\u%04x", c);
                        result += buf;
                    } else {
                        result += c;
                    }
            }
        }
        
        return result;
    }
    
    static void elementToJson(const std::shared_ptr<XmlElement>& elem,
                              std::ostringstream& oss,
                              const Options& opts,
                              size_t level) {
        oss << "{" << nl(opts);
        
        bool first = true;
        
        // Attributes
        if (opts.attributePrefix) {
            for (const auto& [name, value] : elem->getSortedAttributes()) {
                if (!first) oss << "," << nl(opts);
                first = false;
                oss << ind(opts, level + 1) << "\"" << opts.attributePrefixChar << name 
                    << "\": \"" << escapeJson(value) << "\"";
            }
        }
        
        // Text content
        std::string text = elem->getText();
        if (!text.empty()) {
            if (!first) oss << "," << nl(opts);
            first = false;
            oss << ind(opts, level + 1) << "\"" << opts.textNodeKey 
                << "\": \"" << escapeJson(text) << "\"";
        }
        
        // Children
        std::map<std::string, std::vector<std::shared_ptr<XmlElement>>> childGroups;
        for (const auto& child : elem->children()) {
            if (auto childElem = std::dynamic_pointer_cast<XmlElement>(child)) {
                childGroups[childElem->tag()].push_back(childElem);
            }
        }
        
        for (const auto& [tag, children] : childGroups) {
            if (!first) oss << "," << nl(opts);
            first = false;
            
            oss << ind(opts, level + 1) << "\"" << tag << "\": ";
            
            if (children.size() == 1 && !opts.arrayWrapSingleChild) {
                elementToJson(children[0], oss, opts, level + 1);
            } else {
                oss << "[" << nl(opts);
                for (size_t i = 0; i < children.size(); ++i) {
                    if (i > 0) oss << "," << nl(opts);
                    oss << ind(opts, level + 2);
                    elementToJson(children[i], oss, opts, level + 2);
                }
                oss << nl(opts) << ind(opts, level + 1) << "]";
            }
        }
        
        oss << nl(opts) << ind(opts, level) << "}";
    }
};

class JsonToXml {
public:
    struct Options {
        std::string rootElement{"root"};
        std::string attributePrefix{"@"};
        std::string textNodeKey{"#text"};
        bool useArrayItemTag{true};
        std::string arrayItemTag{"item"};
        
        Options() = default;
    };
    
    [[nodiscard]] static Result<XmlDocument> convert(const std::string& jsonStr) {
        return convert(jsonStr, Options{});
    }
    
    [[nodiscard]] static Result<XmlDocument> convert(const std::string& jsonStr, 
                                                      const Options& opts) {
        size_t pos = 0;
        auto result = parseValue(jsonStr, pos, opts.rootElement, opts);
        
        if (!result) {
            return result.error();
        }
        
        return XmlDocument(*result);
    }
    
private:
    static void skipWhitespace(const std::string& str, size_t& pos) {
        while (pos < str.size() && std::isspace(static_cast<unsigned char>(str[pos]))) {
            pos++;
        }
    }
    
    static Result<std::shared_ptr<XmlElement>> parseValue(const std::string& str, 
                                                           size_t& pos,
                                                           const std::string& name,
                                                           const Options& opts) {
        skipWhitespace(str, pos);
        
        if (pos >= str.size()) {
            return XmlError(ErrorCode::ParseError, "Unexpected end of JSON");
        }
        
        auto elem = std::make_shared<XmlElement>(name);
        
        char c = str[pos];
        
        if (c == '{') {
            pos++; // Skip {
            return parseObject(str, pos, elem, opts);
        } else if (c == '[') {
            pos++; // Skip [
            return parseArray(str, pos, elem, name, opts);
        } else if (c == '"') {
            auto strResult = parseString(str, pos);
            if (!strResult) return strResult.error();
            elem->setText(*strResult);
            return elem;
        } else if (c == 't' || c == 'f') {
            // Boolean
            if (str.compare(pos, 4, "true") == 0) {
                elem->setText("true");
                pos += 4;
            } else if (str.compare(pos, 5, "false") == 0) {
                elem->setText("false");
                pos += 5;
            }
            return elem;
        } else if (c == 'n') {
            // Null
            if (str.compare(pos, 4, "null") == 0) {
                pos += 4;
            }
            return elem;
        } else if (c == '-' || std::isdigit(static_cast<unsigned char>(c))) {
            // Number
            size_t start = pos;
            if (c == '-') pos++;
            while (pos < str.size() && (std::isdigit(static_cast<unsigned char>(str[pos])) || 
                   str[pos] == '.' || str[pos] == 'e' || str[pos] == 'E' || 
                   str[pos] == '+' || str[pos] == '-')) {
                pos++;
            }
            elem->setText(str.substr(start, pos - start));
            return elem;
        }
        
        return XmlError(ErrorCode::ParseError, "Invalid JSON value");
    }
    
    static Result<std::shared_ptr<XmlElement>> parseObject(const std::string& str,
                                                            size_t& pos,
                                                            std::shared_ptr<XmlElement> elem,
                                                            const Options& opts) {
        skipWhitespace(str, pos);
        
        while (pos < str.size() && str[pos] != '}') {
            // Parse key
            auto keyResult = parseString(str, pos);
            if (!keyResult) return keyResult.error();
            std::string key = *keyResult;
            
            skipWhitespace(str, pos);
            
            if (pos >= str.size() || str[pos] != ':') {
                return XmlError(ErrorCode::ParseError, "Expected ':' in JSON object");
            }
            pos++; // Skip :
            
            // Check if it's an attribute
            if (key.starts_with(opts.attributePrefix)) {
                skipWhitespace(str, pos);
                auto valueResult = parseString(str, pos);
                if (valueResult) {
                    elem->setAttribute(key.substr(opts.attributePrefix.size()), *valueResult);
                }
            } else if (key == opts.textNodeKey) {
                skipWhitespace(str, pos);
                auto valueResult = parseString(str, pos);
                if (valueResult) {
                    elem->setText(*valueResult);
                }
            } else {
                auto childResult = parseValue(str, pos, key, opts);
                if (!childResult) return childResult.error();
                elem->appendChild(*childResult);
            }
            
            skipWhitespace(str, pos);
            if (pos < str.size() && str[pos] == ',') {
                pos++;
                skipWhitespace(str, pos);
            }
        }
        
        if (pos < str.size()) pos++; // Skip }
        
        return elem;
    }
    
    static Result<std::shared_ptr<XmlElement>> parseArray(const std::string& str,
                                                           size_t& pos,
                                                           std::shared_ptr<XmlElement> elem,
                                                           const std::string& itemName,
                                                           const Options& opts) {
        skipWhitespace(str, pos);
        
        while (pos < str.size() && str[pos] != ']') {
            std::string childName = opts.useArrayItemTag ? opts.arrayItemTag : itemName;
            auto childResult = parseValue(str, pos, childName, opts);
            if (!childResult) return childResult.error();
            elem->appendChild(*childResult);
            
            skipWhitespace(str, pos);
            if (pos < str.size() && str[pos] == ',') {
                pos++;
                skipWhitespace(str, pos);
            }
        }
        
        if (pos < str.size()) pos++; // Skip ]
        
        return elem;
    }
    
    static Result<std::string> parseString(const std::string& str, size_t& pos) {
        skipWhitespace(str, pos);
        
        if (pos >= str.size() || str[pos] != '"') {
            return XmlError(ErrorCode::ParseError, "Expected string in JSON");
        }
        pos++; // Skip opening quote
        
        std::string result;
        while (pos < str.size() && str[pos] != '"') {
            if (str[pos] == '\\' && pos + 1 < str.size()) {
                pos++;
                switch (str[pos]) {
                    case '"':  result += '"'; break;
                    case '\\': result += '\\'; break;
                    case '/':  result += '/'; break;
                    case 'b':  result += '\b'; break;
                    case 'f':  result += '\f'; break;
                    case 'n':  result += '\n'; break;
                    case 'r':  result += '\r'; break;
                    case 't':  result += '\t'; break;
                    case 'u':
                        if (pos + 4 < str.size()) {
                            // Unicode escape - simplified handling
                            pos += 4;
                        }
                        break;
                    default:
                        result += str[pos];
                }
            } else {
                result += str[pos];
            }
            pos++;
        }
        
        if (pos < str.size()) pos++; // Skip closing quote
        
        return result;
    }
};

} // namespace json

// ============================================================================
// XML Canonicalization (C14N)
// ============================================================================

namespace c14n {

class XmlCanonicalizer {
public:
    struct Options {
        bool withComments{false};
        bool exclusive{false};
        std::vector<std::string> inclusiveNamespaces;
        
        Options() = default;
    };
    
    [[nodiscard]] static std::string canonicalize(const XmlDocument& doc) {
        return canonicalize(doc, Options{});
    }
    
    [[nodiscard]] static std::string canonicalize(const XmlDocument& doc, const Options& opts) {
        if (!doc.hasRoot()) return "";
        
        std::ostringstream oss;
        canonicalizeElement(doc.root(), oss, opts, {});
        return oss.str();
    }
    
private:
    static void canonicalizeElement(const std::shared_ptr<XmlElement>& elem,
                                    std::ostringstream& oss,
                                    const Options& opts,
                                    const std::set<std::string>& renderedNs) {
        oss << "<" << elem->getQualifiedName();
        
        // Collect and sort namespace declarations and attributes
        std::vector<std::pair<std::string, std::string>> nsDecls;
        std::vector<std::pair<std::string, std::string>> attrs;
        
        for (const auto& [name, value] : elem->attributes()) {
            if (name == "xmlns" || name.starts_with("xmlns:")) {
                nsDecls.emplace_back(name, value);
            } else {
                attrs.emplace_back(name, value);
            }
        }
        
        // Sort namespace declarations
        std::sort(nsDecls.begin(), nsDecls.end());
        
        // Sort attributes
        std::sort(attrs.begin(), attrs.end());
        
        // Output namespace declarations
        for (const auto& [name, value] : nsDecls) {
            oss << " " << name << "=\"" << escapeC14N(value) << "\"";
        }
        
        // Output attributes
        for (const auto& [name, value] : attrs) {
            oss << " " << name << "=\"" << escapeC14N(value) << "\"";
        }
        
        oss << ">";
        
        // Process children
        for (const auto& child : elem->children()) {
            switch (child->type()) {
                case NodeType::Element:
                    if (auto childElem = std::dynamic_pointer_cast<XmlElement>(child)) {
                        canonicalizeElement(childElem, oss, opts, renderedNs);
                    }
                    break;
                case NodeType::Text:
                    if (auto textNode = std::dynamic_pointer_cast<XmlText>(child)) {
                        oss << escapeC14N(textNode->content());
                    }
                    break;
                case NodeType::CData:
                    if (auto cdataNode = std::dynamic_pointer_cast<XmlCData>(child)) {
                        oss << escapeC14N(cdataNode->content());
                    }
                    break;
                case NodeType::Comment:
                    if (opts.withComments) {
                        if (auto commentNode = std::dynamic_pointer_cast<XmlComment>(child)) {
                            oss << "<!--" << commentNode->comment() << "-->";
                        }
                    }
                    break;
                default:
                    break;
            }
        }
        
        oss << "</" << elem->getQualifiedName() << ">";
    }
    
    static std::string escapeC14N(const std::string& str) {
        std::string result;
        result.reserve(str.size());
        
        for (char c : str) {
            switch (c) {
                case '&':  result += "&amp;"; break;
                case '<':  result += "&lt;"; break;
                case '>':  result += "&gt;"; break;
                case '"':  result += "&quot;"; break;
                case '\r': result += "&#xD;"; break;
                default:   result += c; break;
            }
        }
        
        return result;
    }
};

} // namespace c14n

// ============================================================================
// Thread-Safe Document Wrapper
// ============================================================================

namespace concurrent {

class ThreadSafeXmlDocument {
private:
    XmlDocument doc_;
    mutable std::shared_mutex mutex_;
    
public:
    ThreadSafeXmlDocument() = default;
    explicit ThreadSafeXmlDocument(XmlDocument doc) : doc_(std::move(doc)) {}
    
    template<typename F>
    auto read(F&& func) const -> decltype(func(std::declval<const XmlDocument&>())) {
        std::shared_lock lock(mutex_);
        return func(doc_);
    }
    
    template<typename F>
    auto write(F&& func) -> decltype(func(std::declval<XmlDocument&>())) {
        std::unique_lock lock(mutex_);
        return func(doc_);
    }
    
    [[nodiscard]] std::string toXmlString(bool pretty = true) const {
        std::shared_lock lock(mutex_);
        return doc_.toXmlString(pretty);
    }
    
    [[nodiscard]] XmlDocument clone() const {
        std::shared_lock lock(mutex_);
        return doc_.clone();
    }
    
    void setDocument(XmlDocument doc) {
        std::unique_lock lock(mutex_);
        doc_ = std::move(doc);
    }
};

} // namespace concurrent

// ============================================================================
// Performance Benchmarking
// ============================================================================

namespace benchmark {

struct BenchmarkResult {
    std::string name;
    std::chrono::nanoseconds duration;
    size_t iterations{1};
    
    [[nodiscard]] double milliseconds() const {
        return static_cast<double>(duration.count()) / 1'000'000.0;
    }
    
    [[nodiscard]] double avgMilliseconds() const {
        return milliseconds() / static_cast<double>(iterations);
    }
};

class XmlBenchmark {
public:
    template<typename F>
    static BenchmarkResult measure(const std::string& name, F&& func, size_t iterations = 1) {
        auto start = std::chrono::high_resolution_clock::now();
        
        for (size_t i = 0; i < iterations; ++i) {
            func();
        }
        
        auto end = std::chrono::high_resolution_clock::now();
        
        return BenchmarkResult{
            name,
            std::chrono::duration_cast<std::chrono::nanoseconds>(end - start),
            iterations
        };
    }
    
    static BenchmarkResult measureParsing(const std::string& xml, size_t iterations = 100) {
        return measure("XML Parsing", [&xml]() {
            auto result = XmlDocument::parse(xml);
            (void)result;
        }, iterations);
    }
    
    static BenchmarkResult measureSerialization(const XmlDocument& doc, size_t iterations = 100) {
        return measure("XML Serialization", [&doc]() {
            auto str = doc.toXmlString(true);
            (void)str;
        }, iterations);
    }
    
    static BenchmarkResult measureQuery(const XmlDocument& doc, const std::string& xpath, 
                                        size_t iterations = 1000) {
        return measure("XPath Query", [&doc, &xpath]() {
            auto results = doc.query(xpath);
            (void)results;
        }, iterations);
    }
};

} // namespace benchmark

// ============================================================================
// Input Sanitization
// ============================================================================

namespace security {

class XmlSanitizer {
public:
    struct Options {
        bool removeScripts{true};
        bool removeEventHandlers{true};
        bool removeExternalReferences{true};
        bool normalizeText{true};
        std::vector<std::string> allowedTags;
        std::vector<std::string> allowedAttributes;
        
        Options() = default;
    };
    
    static void sanitize(XmlDocument& doc) {
        sanitize(doc, Options{});
    }
    
    static void sanitize(XmlDocument& doc, const Options& opts) {
        if (doc.hasRoot()) {
            sanitizeElement(doc.root(), opts);
        }
    }
    
    [[nodiscard]] static XmlDocument sanitized(const XmlDocument& doc) {
        return sanitized(doc, Options{});
    }
    
    [[nodiscard]] static XmlDocument sanitized(const XmlDocument& doc, const Options& opts) {
        XmlDocument result = doc.clone();
        sanitize(result, opts);
        return result;
    }
    
private:
    static void sanitizeElement(std::shared_ptr<XmlElement> elem, const Options& opts) {
        // Remove dangerous attributes
        std::vector<std::string> toRemove;
        
        for (const auto& [name, value] : elem->attributes()) {
            if (opts.removeEventHandlers && name.starts_with("on")) {
                toRemove.push_back(name);
            }
            
            if (opts.removeExternalReferences) {
                std::string lowerValue = value;
                std::transform(lowerValue.begin(), lowerValue.end(), lowerValue.begin(), ::tolower);
                if (lowerValue.find("javascript:") != std::string::npos ||
                    lowerValue.find("data:") != std::string::npos) {
                    toRemove.push_back(name);
                }
            }
            
            if (!opts.allowedAttributes.empty()) {
                if (std::find(opts.allowedAttributes.begin(), opts.allowedAttributes.end(), name) == 
                    opts.allowedAttributes.end()) {
                    toRemove.push_back(name);
                }
            }
        }
        
        for (const auto& name : toRemove) {
            elem->removeAttribute(name);
        }
        
        // Process children
        std::vector<std::shared_ptr<XmlNode>> childrenToRemove;
        
        for (const auto& child : elem->children()) {
            if (auto childElem = std::dynamic_pointer_cast<XmlElement>(child)) {
                std::string lowerTag = childElem->tag();
                std::transform(lowerTag.begin(), lowerTag.end(), lowerTag.begin(), ::tolower);
                
                if (opts.removeScripts && (lowerTag == "script" || lowerTag == "style")) {
                    childrenToRemove.push_back(child);
                } else if (!opts.allowedTags.empty()) {
                    if (std::find(opts.allowedTags.begin(), opts.allowedTags.end(), lowerTag) == 
                        opts.allowedTags.end()) {
                        childrenToRemove.push_back(child);
                    } else {
                        sanitizeElement(childElem, opts);
                    }
                } else {
                    sanitizeElement(childElem, opts);
                }
            } else if (auto textNode = std::dynamic_pointer_cast<XmlText>(child)) {
                if (opts.normalizeText) {
                    textNode->setContent(normalizeWhitespace(textNode->content()));
                }
            }
        }
        
        for (const auto& child : childrenToRemove) {
            elem->removeChild(child);
        }
    }
};

} // namespace security

// ============================================================================
// Formatting Utilities
// ============================================================================

class XmlFormatter {
public:
    struct Options {
        size_t indentSize{2};
        bool sortAttributes{false};
        size_t maxLineLength{120};
        bool collapseEmptyElements{true};
        bool preserveCData{true};
        bool preserveComments{true};
        std::string newline{"\n"};
        
        Options() = default;
    };
    
    [[nodiscard]] static std::string format(const XmlDocument& doc) {
        return format(doc, Options{});
    }
    
    [[nodiscard]] static std::string format(const XmlDocument& doc, const Options& opts) {
        std::ostringstream oss;
        
        // Declaration
        oss << "<?xml version=\"" << doc.version() << "\" encoding=\"" << doc.encoding() << "\"";
        if (doc.standalone()) {
            oss << " standalone=\"yes\"";
        }
        oss << "?>" << opts.newline;
        
        // Processing instructions
        for (const auto& pi : doc.processingInstructions()) {
            oss << pi->toXmlString(0) << opts.newline;
        }
        
        // DOCTYPE
        if (!doc.doctype().empty()) {
            oss << doc.doctype() << opts.newline;
        }
        
        // Root
        if (doc.hasRoot()) {
            formatElement(doc.root(), oss, opts, 0);
        }
        
        return oss.str();
    }
    
private:
    static void formatElement(const std::shared_ptr<XmlElement>& elem,
                              std::ostringstream& oss,
                              const Options& opts,
                              size_t level) {
        std::string indent(level * opts.indentSize, ' ');
        
        oss << indent << "<" << elem->getQualifiedName();
        
        // Attributes
        auto attrs = opts.sortAttributes ? 
                     std::vector<std::pair<std::string, std::string>>(
                         elem->attributes().begin(), elem->attributes().end()) :
                     std::vector<std::pair<std::string, std::string>>(
                         elem->attributes().begin(), elem->attributes().end());
        
        if (opts.sortAttributes) {
            std::sort(attrs.begin(), attrs.end());
        }
        
        for (const auto& [name, value] : attrs) {
            oss << " " << name << "=\"" << escapeXml(value) << "\"";
        }
        
        if (elem->children().empty() && opts.collapseEmptyElements) {
            oss << " />";
            return;
        }
        
        oss << ">";
        
        bool hasElementChildren = false;
        for (const auto& child : elem->children()) {
            if (child->type() == NodeType::Element) {
                hasElementChildren = true;
                break;
            }
        }
        
        if (hasElementChildren) {
            oss << opts.newline;
            
            for (const auto& child : elem->children()) {
                if (auto childElem = std::dynamic_pointer_cast<XmlElement>(child)) {
                    formatElement(childElem, oss, opts, level + 1);
                    oss << opts.newline;
                } else if (auto textNode = std::dynamic_pointer_cast<XmlText>(child)) {
                    std::string text = trim(textNode->content());
                    if (!text.empty()) {
                        oss << std::string((level + 1) * opts.indentSize, ' ') << text << opts.newline;
                    }
                } else if (opts.preserveComments && child->type() == NodeType::Comment) {
                    oss << child->toXmlString(level + 1) << opts.newline;
                } else if (opts.preserveCData && child->type() == NodeType::CData) {
                    oss << child->toXmlString(level + 1) << opts.newline;
                }
            }
            
            oss << indent;
        } else {
            for (const auto& child : elem->children()) {
                oss << child->toXmlString(0);
            }
        }
        
        oss << "</" << elem->getQualifiedName() << ">";
    }
};

class XmlMinifier {
public:
    [[nodiscard]] static std::string minify(const XmlDocument& doc) {
        return doc.toMinifiedXml();
    }
    
    [[nodiscard]] static std::string minify(const std::string& xml) {
        auto result = XmlDocument::parse(xml);
        if (result) {
            return result->toMinifiedXml();
        }
        
        // Fallback: basic minification
        std::string minified;
        minified.reserve(xml.size());
        
        bool inTag = false;
        bool inString = false;
        char stringChar = 0;
        bool lastWasSpace = false;
        
        for (size_t i = 0; i < xml.size(); ++i) {
            char c = xml[i];
            
            if (!inTag && c == '<') {
                inTag = true;
                minified += c;
                lastWasSpace = false;
            } else if (inTag && !inString && c == '>') {
                inTag = false;
                minified += c;
                lastWasSpace = false;
            } else if (inTag && !inString && (c == '"' || c == '\'')) {
                inString = true;
                stringChar = c;
                minified += c;
            } else if (inString && c == stringChar) {
                inString = false;
                minified += c;
            } else if (!inTag && std::isspace(static_cast<unsigned char>(c))) {
                if (!lastWasSpace) {
                    minified += ' ';
                    lastWasSpace = true;
                }
            } else if (inTag && !inString && std::isspace(static_cast<unsigned char>(c))) {
                if (!lastWasSpace) {
                    minified += ' ';
                    lastWasSpace = true;
                }
            } else {
                minified += c;
                lastWasSpace = false;
            }
        }
        
        return minified;
    }
};

// ============================================================================
// File I/O Utilities (Enhanced in v4.0.0)
// ============================================================================

namespace io {

[[nodiscard]] inline std::string readFile(const std::string& path) {
    std::ifstream file(path, std::ios::binary | std::ios::ate);
    if (!file) {
        throw std::runtime_error("Cannot open file: " + path);
    }
    
    auto size = file.tellg();
    file.seekg(0, std::ios::beg);
    
    std::string content;
    content.resize(static_cast<size_t>(size));
    file.read(content.data(), size);
    
    return content;
}

inline void writeFile(const std::string& path, const std::string& content) {
    std::ofstream file(path, std::ios::binary);
    if (!file) {
        throw std::runtime_error("Cannot create file: " + path);
    }
    file.write(content.data(), static_cast<std::streamsize>(content.size()));
}

[[nodiscard]] inline bool fileExists(const std::string& path) {
    std::ifstream file(path);
    return file.good();
}

// v4.0.0: Binary file I/O utilities
inline void writeBinaryFile(const std::string& path, const std::vector<uint8_t>& data) {
    std::ofstream file(path, std::ios::binary);
    if (!file) {
        throw std::runtime_error("Cannot create file: " + path);
    }
    file.write(reinterpret_cast<const char*>(data.data()), 
               static_cast<std::streamsize>(data.size()));
}

[[nodiscard]] inline std::vector<uint8_t> readBinaryFile(const std::string& path) {
    std::ifstream file(path, std::ios::binary | std::ios::ate);
    if (!file) {
        throw std::runtime_error("Cannot open file: " + path);
    }
    
    auto size = file.tellg();
    file.seekg(0, std::ios::beg);
    
    std::vector<uint8_t> data(static_cast<size_t>(size));
    file.read(reinterpret_cast<char*>(data.data()), size);
    
    return data;
}

} // namespace io

// ============================================================================
// Document Statistics (NEW in v4.0.0)
// ============================================================================

struct DocumentStatistics {
    size_t elementCount{0};
    size_t textNodeCount{0};
    size_t commentCount{0};
    size_t cdataCount{0};
    size_t processingInstructionCount{0};
    size_t attributeCount{0};
    size_t maxDepth{0};
    size_t totalTextLength{0};
    size_t uniqueElementNames{0};
    size_t uniqueAttributeNames{0};
    
    [[nodiscard]] size_t totalNodeCount() const {
        return elementCount + textNodeCount + commentCount + cdataCount + processingInstructionCount;
    }
    
    [[nodiscard]] std::string toString() const {
        std::ostringstream oss;
        oss << "Document Statistics:\n";
        oss << "  Total Nodes: " << totalNodeCount() << "\n";
        oss << "  Elements: " << elementCount << "\n";
        oss << "  Text Nodes: " << textNodeCount << "\n";
        oss << "  Comments: " << commentCount << "\n";
        oss << "  CDATA Sections: " << cdataCount << "\n";
        oss << "  Processing Instructions: " << processingInstructionCount << "\n";
        oss << "  Attributes: " << attributeCount << "\n";
        oss << "  Max Depth: " << maxDepth << "\n";
        oss << "  Total Text Length: " << totalTextLength << " bytes\n";
        oss << "  Unique Element Names: " << uniqueElementNames << "\n";
        oss << "  Unique Attribute Names: " << uniqueAttributeNames;
        return oss.str();
    }
};

class DocumentAnalyzer {
public:
    [[nodiscard]] static DocumentStatistics analyze(const XmlDocument& doc) {
        DocumentStatistics stats;
        std::set<std::string> elementNames;
        std::set<std::string> attributeNames;
        
        if (doc.hasRoot()) {
            analyzeElement(doc.root(), stats, elementNames, attributeNames, 0);
        }
        
        stats.uniqueElementNames = elementNames.size();
        stats.uniqueAttributeNames = attributeNames.size();
        
        return stats;
    }
    
private:
    static void analyzeElement(const std::shared_ptr<XmlElement>& elem,
                               DocumentStatistics& stats,
                               std::set<std::string>& elementNames,
                               std::set<std::string>& attributeNames,
                               size_t depth) {
        stats.elementCount++;
        stats.maxDepth = std::max(stats.maxDepth, depth);
        elementNames.insert(elem->tag());
        
        for (const auto& [name, _] : elem->attributes()) {
            stats.attributeCount++;
            attributeNames.insert(name);
        }
        
        for (const auto& child : elem->children()) {
            switch (child->type()) {
                case NodeType::Element:
                    if (auto childElem = std::dynamic_pointer_cast<XmlElement>(child)) {
                        analyzeElement(childElem, stats, elementNames, attributeNames, depth + 1);
                    }
                    break;
                case NodeType::Text:
                    stats.textNodeCount++;
                    if (auto text = std::dynamic_pointer_cast<XmlText>(child)) {
                        stats.totalTextLength += text->content().size();
                    }
                    break;
                case NodeType::Comment:
                    stats.commentCount++;
                    break;
                case NodeType::CData:
                    stats.cdataCount++;
                    if (auto cdata = std::dynamic_pointer_cast<XmlCData>(child)) {
                        stats.totalTextLength += cdata->content().size();
                    }
                    break;
                case NodeType::ProcessingInstruction:
                    stats.processingInstructionCount++;
                    break;
                default:
                    break;
            }
        }
    }
};

// ============================================================================
// XPath Functions (Enhanced in v4.0.0)
// ============================================================================

namespace xpath {

// String functions
[[nodiscard]] inline bool contains(const std::string& str, const std::string& substr) {
    return str.find(substr) != std::string::npos;
}

[[nodiscard]] inline bool startsWith(const std::string& str, const std::string& prefix) {
    return str.size() >= prefix.size() && str.compare(0, prefix.size(), prefix) == 0;
}

[[nodiscard]] inline bool endsWith(const std::string& str, const std::string& suffix) {
    return str.size() >= suffix.size() && 
           str.compare(str.size() - suffix.size(), suffix.size(), suffix) == 0;
}

[[nodiscard]] inline std::string substringBefore(const std::string& str, const std::string& delim) {
    auto pos = str.find(delim);
    return pos != std::string::npos ? str.substr(0, pos) : "";
}

[[nodiscard]] inline std::string substringAfter(const std::string& str, const std::string& delim) {
    auto pos = str.find(delim);
    return pos != std::string::npos ? str.substr(pos + delim.size()) : "";
}

[[nodiscard]] inline std::string normalizeSpace(const std::string& str) {
    return normalizeWhitespace(str);
}

[[nodiscard]] inline std::string translate(const std::string& str, 
                                            const std::string& from, 
                                            const std::string& to) {
    std::string result = str;
    for (char& c : result) {
        auto pos = from.find(c);
        if (pos != std::string::npos) {
            c = pos < to.size() ? to[pos] : ' ';
        }
    }
    return result;
}

// Numeric functions
[[nodiscard]] inline size_t count(const std::vector<std::shared_ptr<XmlElement>>& nodes) {
    return nodes.size();
}

[[nodiscard]] inline double sum(const std::vector<std::shared_ptr<XmlElement>>& nodes) {
    double total = 0.0;
    for (const auto& node : nodes) {
        try {
            total += std::stod(node->getText());
        } catch (...) {
            // Ignore non-numeric values
        }
    }
    return total;
}

// Boolean functions
[[nodiscard]] inline bool booleanValue(const std::string& str) {
    return !str.empty() && str != "0" && str != "false";
}

[[nodiscard]] inline bool not_(bool value) {
    return !value;
}

// v4.0.0: Additional numeric functions
[[nodiscard]] inline double number(const std::string& str) {
    try {
        return std::stod(str);
    } catch (...) {
        return std::numeric_limits<double>::quiet_NaN();
    }
}

[[nodiscard]] inline double floor(double value) {
    return std::floor(value);
}

[[nodiscard]] inline double ceiling(double value) {
    return std::ceil(value);
}

[[nodiscard]] inline double round(double value) {
    return std::round(value);
}

[[nodiscard]] inline std::string concat(const std::vector<std::string>& parts) {
    std::string result;
    for (const auto& part : parts) {
        result += part;
    }
    return result;
}

[[nodiscard]] inline size_t stringLength(const std::string& str) {
    return str.size();
}

} // namespace xpath

// ============================================================================
// v4.0.0: String Interning Pool for Memory Optimization
// ============================================================================

class StringPool {
private:
    std::unordered_set<std::string> pool_;
    mutable std::shared_mutex mutex_;
    std::atomic<size_t> hits_{0};
    std::atomic<size_t> misses_{0};
    
public:
    [[nodiscard]] const std::string& intern(const std::string& str) {
        if (str.length() < config::INTERN_THRESHOLD) {
            return str;
        }
        
        std::shared_lock<std::shared_mutex> readLock(mutex_);
        auto it = pool_.find(str);
        if (it != pool_.end()) {
            ++hits_;
            return *it;
        }
        
        readLock.unlock();
        std::unique_lock<std::shared_mutex> writeLock(mutex_);
        
        it = pool_.find(str);
        if (it != pool_.end()) {
            ++hits_;
            return *it;
        }
        
        ++misses_;
        auto [insertIt, inserted] = pool_.insert(str);
        return *insertIt;
    }
    
    void clear() {
        std::unique_lock<std::shared_mutex> lock(mutex_);
        pool_.clear();
        hits_ = 0;
        misses_ = 0;
    }
    
    [[nodiscard]] size_t size() const {
        std::shared_lock<std::shared_mutex> lock(mutex_);
        return pool_.size();
    }
    
    [[nodiscard]] size_t hits() const { return hits_.load(); }
    [[nodiscard]] size_t misses() const { return misses_.load(); }
    
    [[nodiscard]] double hitRate() const {
        size_t total = hits_.load() + misses_.load();
        return total > 0 ? static_cast<double>(hits_.load()) / total : 0.0;
    }
    
    [[nodiscard]] std::string getStatistics() const {
        std::ostringstream oss;
        oss << "String Pool Statistics:\n";
        oss << "  Pool Size: " << size() << " strings\n";
        oss << "  Cache Hits: " << hits() << "\n";
        oss << "  Cache Misses: " << misses() << "\n";
        oss << "  Hit Rate: " << std::fixed << std::setprecision(2) 
            << (hitRate() * 100) << "%\n";
        return oss.str();
    }
};

inline StringPool& getStringPool() {
    static StringPool pool;
    return pool;
}

// ============================================================================
// v4.0.0: Binary XML Format
// ============================================================================

namespace binary {

class BinaryXmlWriter {
private:
    std::vector<uint8_t> buffer_;
    std::unordered_map<std::string, uint16_t> stringTable_;
    
public:
    [[nodiscard]] std::vector<uint8_t> serialize(const XmlDocument& doc) {
        buffer_.clear();
        stringTable_.clear();
        
        // Write magic number
        writeUint32(config::BINARY_MAGIC);
        
        // Write version
        writeUint16(config::BINARY_VERSION);
        
        // Write document info
        writeString(doc.version());
        writeString(doc.encoding());
        writeBool(doc.standalone());
        
        // Write root element
        if (doc.hasRoot()) {
            writeBool(true);
            writeElement(doc.root());
        } else {
            writeBool(false);
        }
        
        return buffer_;
    }
    
private:
    void writeByte(uint8_t b) {
        buffer_.push_back(b);
    }
    
    void writeUint16(uint16_t v) {
        buffer_.push_back(static_cast<uint8_t>(v & 0xFF));
        buffer_.push_back(static_cast<uint8_t>((v >> 8) & 0xFF));
    }
    
    void writeUint32(uint32_t v) {
        buffer_.push_back(static_cast<uint8_t>(v & 0xFF));
        buffer_.push_back(static_cast<uint8_t>((v >> 8) & 0xFF));
        buffer_.push_back(static_cast<uint8_t>((v >> 16) & 0xFF));
        buffer_.push_back(static_cast<uint8_t>((v >> 24) & 0xFF));
    }
    
    void writeBool(bool b) {
        writeByte(b ? 1 : 0);
    }
    
    void writeString(const std::string& s) {
        auto it = stringTable_.find(s);
        if (it != stringTable_.end()) {
            writeByte(1);
            writeUint16(it->second);
        } else {
            writeByte(0);
            writeUint32(static_cast<uint32_t>(s.size()));
            for (char c : s) {
                writeByte(static_cast<uint8_t>(c));
            }
            
            if (stringTable_.size() < 65535) {
                stringTable_[s] = static_cast<uint16_t>(stringTable_.size());
            }
        }
    }
    
    void writeElement(const std::shared_ptr<XmlElement>& elem) {
        writeString(elem->tag());
        
        // Attributes
        writeUint16(static_cast<uint16_t>(elem->attributes().size()));
        for (const auto& [name, value] : elem->attributes()) {
            writeString(name);
            writeString(value);
        }
        
        // Children
        writeUint32(static_cast<uint32_t>(elem->children().size()));
        for (const auto& child : elem->children()) {
            writeByte(static_cast<uint8_t>(child->type()));
            
            switch (child->type()) {
                case NodeType::Element:
                    writeElement(std::static_pointer_cast<XmlElement>(child));
                    break;
                case NodeType::Text:
                    writeString(std::static_pointer_cast<XmlText>(child)->content());
                    break;
                case NodeType::Comment:
                    writeString(std::static_pointer_cast<XmlComment>(child)->comment());
                    break;
                case NodeType::CData:
                    writeString(std::static_pointer_cast<XmlCData>(child)->content());
                    break;
                case NodeType::ProcessingInstruction: {
                    auto pi = std::static_pointer_cast<XmlProcessingInstruction>(child);
                    writeString(pi->target());
                    writeString(pi->data());
                    break;
                }
                default:
                    break;
            }
        }
    }
};

class BinaryXmlReader {
private:
    const std::vector<uint8_t>* data_{nullptr};
    size_t pos_{0};
    std::vector<std::string> stringTable_;
    
public:
    [[nodiscard]] Result<XmlDocument> deserialize(const std::vector<uint8_t>& data) {
        data_ = &data;
        pos_ = 0;
        stringTable_.clear();
        
        if (data.size() < 6) {
            return XmlError(ErrorCode::BinaryFormatError, "File too small");
        }
        
        uint32_t magic = readUint32();
        if (magic != config::BINARY_MAGIC) {
            return XmlError(ErrorCode::BinaryFormatError, "Invalid magic number");
        }
        
        uint16_t version = readUint16();
        if (version > config::BINARY_VERSION) {
            return XmlError(ErrorCode::VersionMismatch, 
                "Binary format version " + std::to_string(version) + 
                " not supported (max: " + std::to_string(config::BINARY_VERSION) + ")");
        }
        
        XmlDocument doc;
        doc.setVersion(readString());
        doc.setEncoding(readString());
        doc.setStandalone(readBool());
        
        if (readBool()) {
            auto root = readElement();
            if (!root) {
                return XmlError(ErrorCode::BinaryFormatError, "Failed to read root element");
            }
            doc.setRoot(root);
        }
        
        return doc;
    }
    
private:
    uint8_t readByte() {
        if (pos_ >= data_->size()) return 0;
        return (*data_)[pos_++];
    }
    
    uint16_t readUint16() {
        uint16_t v = readByte();
        v |= static_cast<uint16_t>(readByte()) << 8;
        return v;
    }
    
    uint32_t readUint32() {
        uint32_t v = readByte();
        v |= static_cast<uint32_t>(readByte()) << 8;
        v |= static_cast<uint32_t>(readByte()) << 16;
        v |= static_cast<uint32_t>(readByte()) << 24;
        return v;
    }
    
    bool readBool() {
        return readByte() != 0;
    }
    
    std::string readString() {
        uint8_t type = readByte();
        
        if (type == 1) {
            uint16_t index = readUint16();
            if (index < stringTable_.size()) {
                return stringTable_[index];
            }
            return "";
        }
        
        uint32_t len = readUint32();
        std::string s;
        s.reserve(len);
        
        for (uint32_t i = 0; i < len && pos_ < data_->size(); ++i) {
            s += static_cast<char>(readByte());
        }
        
        stringTable_.push_back(s);
        return s;
    }
    
    std::shared_ptr<XmlElement> readElement() {
        std::string tag = readString();
        auto elem = std::make_shared<XmlElement>(tag);
        
        uint16_t attrCount = readUint16();
        for (uint16_t i = 0; i < attrCount; ++i) {
            std::string name = readString();
            std::string value = readString();
            elem->setAttribute(name, value);
        }
        
        uint32_t childCount = readUint32();
        for (uint32_t i = 0; i < childCount; ++i) {
            NodeType type = static_cast<NodeType>(readByte());
            
            switch (type) {
                case NodeType::Element:
                    elem->appendChild(readElement());
                    break;
                case NodeType::Text:
                    elem->appendChild(std::make_shared<XmlText>(readString()));
                    break;
                case NodeType::Comment:
                    elem->appendChild(std::make_shared<XmlComment>(readString()));
                    break;
                case NodeType::CData:
                    elem->appendChild(std::make_shared<XmlCData>(readString()));
                    break;
                case NodeType::ProcessingInstruction: {
                    std::string target = readString();
                    std::string pdata = readString();
                    elem->appendChild(std::make_shared<XmlProcessingInstruction>(target, pdata));
                    break;
                }
                default:
                    break;
            }
        }
        
        return elem;
    }
};

} // namespace binary

// ============================================================================
// v4.0.0: Pretty Printer Configuration
// ============================================================================

struct PrettyPrintConfig {
    size_t indentSize{2};
    char indentChar{' '};
    bool newlineAfterDeclaration{true};
    bool sortAttributes{false};
    bool omitXmlDeclaration{false};
    bool collapseEmptyElements{true};
    std::string lineEnding{"\n"};
};

// ============================================================================
// v4.0.0: Document Event System (Observer Pattern)
// ============================================================================

enum class DocumentEventType {
    NodeAdded,
    NodeRemoved,
    NodeModified,
    AttributeChanged,
    TextChanged,
    DocumentLoaded,
    DocumentSaved,
    ValidationCompleted
};

struct DocumentEvent {
    DocumentEventType type;
    std::string nodePath;
    std::string oldValue;
    std::string newValue;
    std::chrono::system_clock::time_point timestamp;
    
    DocumentEvent(DocumentEventType t, std::string path = "", 
                  std::string oldVal = "", std::string newVal = "")
        : type(t), nodePath(std::move(path)), 
          oldValue(std::move(oldVal)), newValue(std::move(newVal)),
          timestamp(std::chrono::system_clock::now()) {}
};

class DocumentEventListener {
public:
    virtual ~DocumentEventListener() = default;
    virtual void onEvent(const DocumentEvent& event) = 0;
};

class DocumentEventManager {
private:
    std::vector<std::weak_ptr<DocumentEventListener>> listeners_;
    mutable std::mutex mutex_;
    bool enabled_{true};
    
public:
    void addListener(std::shared_ptr<DocumentEventListener> listener) {
        std::lock_guard<std::mutex> lock(mutex_);
        listeners_.push_back(listener);
    }
    
    void removeExpiredListeners() {
        std::lock_guard<std::mutex> lock(mutex_);
        listeners_.erase(
            std::remove_if(listeners_.begin(), listeners_.end(),
                [](const std::weak_ptr<DocumentEventListener>& wp) {
                    return wp.expired();
                }),
            listeners_.end());
    }
    
    void fireEvent(const DocumentEvent& event) {
        if (!enabled_) return;
        
        std::lock_guard<std::mutex> lock(mutex_);
        for (auto& weakListener : listeners_) {
            if (auto listener = weakListener.lock()) {
                listener->onEvent(event);
            }
        }
    }
    
    void setEnabled(bool enabled) { enabled_ = enabled; }
    [[nodiscard]] bool isEnabled() const { return enabled_; }
};

// ============================================================================
// v4.0.0: Undo/Redo Support (Command Pattern)
// ============================================================================

class DocumentCommand {
public:
    virtual ~DocumentCommand() = default;
    virtual void execute() = 0;
    virtual void undo() = 0;
    [[nodiscard]] virtual std::string description() const = 0;
};

class UndoManager {
private:
    std::deque<std::unique_ptr<DocumentCommand>> undoStack_;
    std::deque<std::unique_ptr<DocumentCommand>> redoStack_;
    size_t maxHistory_{config::MAX_UNDO_HISTORY};
    mutable std::mutex mutex_;
    
public:
    void execute(std::unique_ptr<DocumentCommand> command) {
        std::lock_guard<std::mutex> lock(mutex_);
        command->execute();
        undoStack_.push_back(std::move(command));
        redoStack_.clear();
        
        while (undoStack_.size() > maxHistory_) {
            undoStack_.pop_front();
        }
    }
    
    bool undo() {
        std::lock_guard<std::mutex> lock(mutex_);
        if (undoStack_.empty()) return false;
        
        auto command = std::move(undoStack_.back());
        undoStack_.pop_back();
        command->undo();
        redoStack_.push_back(std::move(command));
        return true;
    }
    
    bool redo() {
        std::lock_guard<std::mutex> lock(mutex_);
        if (redoStack_.empty()) return false;
        
        auto command = std::move(redoStack_.back());
        redoStack_.pop_back();
        command->execute();
        undoStack_.push_back(std::move(command));
        return true;
    }
    
    [[nodiscard]] bool canUndo() const {
        std::lock_guard<std::mutex> lock(mutex_);
        return !undoStack_.empty();
    }
    
    [[nodiscard]] bool canRedo() const {
        std::lock_guard<std::mutex> lock(mutex_);
        return !redoStack_.empty();
    }
    
    void clear() {
        std::lock_guard<std::mutex> lock(mutex_);
        undoStack_.clear();
        redoStack_.clear();
    }
    
    [[nodiscard]] size_t undoCount() const {
        std::lock_guard<std::mutex> lock(mutex_);
        return undoStack_.size();
    }
    
    [[nodiscard]] size_t redoCount() const {
        std::lock_guard<std::mutex> lock(mutex_);
        return redoStack_.size();
    }
    
    void setMaxHistory(size_t max) { maxHistory_ = max; }
};

// ============================================================================
// v4.0.0: Async Parsing with Progress Callbacks
// ============================================================================

using ProgressCallback = std::function<void(size_t bytesProcessed, size_t totalBytes, double percentage)>;
using CompletionCallback = std::function<void(Result<XmlDocument>)>;

struct AsyncParseOptions {
    ProgressCallback onProgress;
    CompletionCallback onComplete;
    size_t chunkSize{config::CHUNK_SIZE};
    bool cancelRequested{false};
};

class AsyncParser {
private:
    std::atomic<bool> cancelled_{false};
    std::atomic<size_t> bytesProcessed_{0};
    
public:
    std::future<Result<XmlDocument>> parseAsync(const std::string& xml, 
                                                 AsyncParseOptions options = {}) {
        cancelled_ = false;
        bytesProcessed_ = 0;
        
        return std::async(std::launch::async, [this, xml, options]() -> Result<XmlDocument> {
            size_t totalSize = xml.size();
            
            // Report initial progress
            if (options.onProgress) {
                options.onProgress(0, totalSize, 0.0);
            }
            
            // Check for cancellation
            if (cancelled_.load()) {
                return XmlError(ErrorCode::CancellationError, "Parse cancelled");
            }
            
            // Parse the document
            auto result = XmlDocument::parse(xml);
            
            bytesProcessed_ = totalSize;
            
            // Report completion progress
            if (options.onProgress) {
                options.onProgress(totalSize, totalSize, 100.0);
            }
            
            // Call completion callback
            if (options.onComplete) {
                options.onComplete(result);
            }
            
            return result;
        });
    }
    
    std::future<Result<XmlDocument>> parseFileAsync(const std::string& path,
                                                     AsyncParseOptions options = {}) {
        cancelled_ = false;
        bytesProcessed_ = 0;
        
        return std::async(std::launch::async, [this, path, options]() -> Result<XmlDocument> {
            try {
                std::string content = io::readFile(path);
                size_t totalSize = content.size();
                
                if (options.onProgress) {
                    options.onProgress(0, totalSize, 0.0);
                }
                
                if (cancelled_.load()) {
                    return XmlError(ErrorCode::CancellationError, "Parse cancelled");
                }
                
                auto result = XmlDocument::parse(content);
                
                bytesProcessed_ = totalSize;
                
                if (options.onProgress) {
                    options.onProgress(totalSize, totalSize, 100.0);
                }
                
                if (options.onComplete) {
                    options.onComplete(result);
                }
                
                return result;
            } catch (const std::exception& e) {
                return XmlError(ErrorCode::FileIOError, e.what());
            }
        });
    }
    
    void cancel() { cancelled_ = true; }
    [[nodiscard]] bool isCancelled() const { return cancelled_.load(); }
    [[nodiscard]] size_t bytesProcessed() const { return bytesProcessed_.load(); }
};

// ============================================================================
// v4.0.0: XML Fragment Parsing
// ============================================================================

class FragmentParser {
public:
    [[nodiscard]] static Result<std::vector<std::shared_ptr<XmlNode>>> 
    parseFragment(const std::string& fragment) {
        // Wrap fragment in a temporary root for parsing
        std::string wrapped = "<__fragment__>" + fragment + "</__fragment__>";
        
        auto result = XmlDocument::parse(wrapped);
        if (!result) {
            return result.error();
        }
        
        std::vector<std::shared_ptr<XmlNode>> nodes;
        if (result->hasRoot()) {
            for (const auto& child : result->root()->children()) {
                nodes.push_back(child);
            }
        }
        
        return nodes;
    }
    
    [[nodiscard]] static Result<std::shared_ptr<XmlElement>> 
    parseElement(const std::string& elementXml) {
        auto result = XmlDocument::parse(elementXml);
        if (!result) {
            return result.error();
        }
        
        if (!result->hasRoot()) {
            return XmlError(ErrorCode::ParseError, "No root element found");
        }
        
        return result->root();
    }
};

// ============================================================================
// v4.0.0: Streaming XML Writer
// ============================================================================

class StreamingXmlWriter {
private:
    std::ostream& output_;
    std::stack<std::string> elementStack_;
    bool inElement_{false};
    size_t indentLevel_{0};
    PrettyPrintConfig config_;
    
public:
    explicit StreamingXmlWriter(std::ostream& output, PrettyPrintConfig config = {})
        : output_(output), config_(std::move(config)) {}
    
    StreamingXmlWriter& declaration(const std::string& version = "1.0",
                                     const std::string& encoding = "UTF-8") {
        if (!config_.omitXmlDeclaration) {
            output_ << "<?xml version=\"" << version << "\" encoding=\"" << encoding << "\"?>";
            if (config_.newlineAfterDeclaration) {
                output_ << config_.lineEnding;
            }
        }
        return *this;
    }
    
    StreamingXmlWriter& startElement(const std::string& tag) {
        closeOpenTag();
        writeIndent();
        output_ << "<" << tag;
        elementStack_.push(tag);
        inElement_ = true;
        indentLevel_++;
        return *this;
    }
    
    StreamingXmlWriter& attribute(const std::string& name, const std::string& value) {
        if (inElement_) {
            output_ << " " << name << "=\"" << escapeAttribute(value) << "\"";
        }
        return *this;
    }
    
    StreamingXmlWriter& text(const std::string& content) {
        closeOpenTag();
        output_ << escapeText(content);
        return *this;
    }
    
    StreamingXmlWriter& cdata(const std::string& content) {
        closeOpenTag();
        output_ << "<![CDATA[" << content << "]]>";
        return *this;
    }
    
    StreamingXmlWriter& comment(const std::string& content) {
        closeOpenTag();
        writeIndent();
        output_ << "<!--" << content << "-->" << config_.lineEnding;
        return *this;
    }
    
    StreamingXmlWriter& endElement() {
        if (elementStack_.empty()) return *this;
        
        indentLevel_--;
        std::string tag = elementStack_.top();
        elementStack_.pop();
        
        if (inElement_ && config_.collapseEmptyElements) {
            output_ << "/>" << config_.lineEnding;
            inElement_ = false;
        } else {
            closeOpenTag();
            writeIndent();
            output_ << "</" << tag << ">" << config_.lineEnding;
        }
        
        return *this;
    }
    
    void flush() { output_.flush(); }
    
    [[nodiscard]] size_t depth() const { return elementStack_.size(); }
    
private:
    void closeOpenTag() {
        if (inElement_) {
            output_ << ">" << config_.lineEnding;
            inElement_ = false;
        }
    }
    
    void writeIndent() {
        for (size_t i = 0; i < indentLevel_ * config_.indentSize; ++i) {
            output_ << config_.indentChar;
        }
    }
    
    [[nodiscard]] static std::string escapeText(const std::string& text) {
        std::string result;
        result.reserve(text.size() * 1.1);
        for (char c : text) {
            switch (c) {
                case '&': result += "&amp;"; break;
                case '<': result += "&lt;"; break;
                case '>': result += "&gt;"; break;
                default: result += c; break;
            }
        }
        return result;
    }
    
    [[nodiscard]] static std::string escapeAttribute(const std::string& attr) {
        std::string result;
        result.reserve(attr.size() * 1.1);
        for (char c : attr) {
            switch (c) {
                case '&': result += "&amp;"; break;
                case '<': result += "&lt;"; break;
                case '>': result += "&gt;"; break;
                case '"': result += "&quot;"; break;
                case '\'': result += "&apos;"; break;
                default: result += c; break;
            }
        }
        return result;
    }
};

// ============================================================================
// v4.0.0: Document Cloning
// ============================================================================

class DocumentCloner {
public:
    [[nodiscard]] static std::shared_ptr<XmlElement> 
    cloneElement(const std::shared_ptr<XmlElement>& source, bool deep = true) {
        if (!source) return nullptr;
        
        auto clone = std::make_shared<XmlElement>(source->tag());
        
        // Copy attributes
        for (const auto& [name, value] : source->attributes()) {
            clone->setAttribute(name, value);
        }
        
        // Deep clone: copy children
        if (deep) {
            for (const auto& child : source->children()) {
                clone->appendChild(cloneNode(child, true));
            }
        }
        
        return clone;
    }
    
    [[nodiscard]] static std::shared_ptr<XmlNode> 
    cloneNode(const std::shared_ptr<XmlNode>& source, bool deep = true) {
        if (!source) return nullptr;
        
        switch (source->type()) {
            case NodeType::Element:
                return cloneElement(std::static_pointer_cast<XmlElement>(source), deep);
            case NodeType::Text:
                return std::make_shared<XmlText>(
                    std::static_pointer_cast<XmlText>(source)->content());
            case NodeType::Comment:
                return std::make_shared<XmlComment>(
                    std::static_pointer_cast<XmlComment>(source)->comment());
            case NodeType::CData:
                return std::make_shared<XmlCData>(
                    std::static_pointer_cast<XmlCData>(source)->content());
            case NodeType::ProcessingInstruction: {
                auto pi = std::static_pointer_cast<XmlProcessingInstruction>(source);
                return std::make_shared<XmlProcessingInstruction>(pi->target(), pi->data());
            }
            default:
                return nullptr;
        }
    }
    
    [[nodiscard]] static XmlDocument cloneDocument(const XmlDocument& source) {
        XmlDocument clone;
        clone.setVersion(source.version());
        clone.setEncoding(source.encoding());
        clone.setStandalone(source.standalone());
        
        if (source.hasRoot()) {
            clone.setRoot(cloneElement(source.root(), true));
        }
        
        return clone;
    }
};

// ============================================================================
// v4.0.0: XML Template Engine
// ============================================================================

class XmlTemplateEngine {
public:
    using VariableMap = std::map<std::string, std::string>;
    
    [[nodiscard]] static std::string 
    render(const std::string& templateXml, const VariableMap& variables,
           const std::string& prefix = "${", const std::string& suffix = "}") {
        std::string result = templateXml;
        
        for (const auto& [key, value] : variables) {
            std::string placeholder = prefix + key + suffix;
            size_t pos = 0;
            while ((pos = result.find(placeholder, pos)) != std::string::npos) {
                result.replace(pos, placeholder.length(), value);
                pos += value.length();
            }
        }
        
        return result;
    }
    
    [[nodiscard]] static Result<XmlDocument> 
    renderDocument(const std::string& templateXml, const VariableMap& variables,
                   const std::string& prefix = "${", const std::string& suffix = "}") {
        std::string rendered = render(templateXml, variables, prefix, suffix);
        return XmlDocument::parse(rendered);
    }
    
    [[nodiscard]] static std::vector<std::string> 
    extractVariables(const std::string& templateXml,
                     const std::string& prefix = "${", const std::string& suffix = "}") {
        std::vector<std::string> variables;
        std::set<std::string> seen;
        
        size_t pos = 0;
        while ((pos = templateXml.find(prefix, pos)) != std::string::npos) {
            size_t endPos = templateXml.find(suffix, pos + prefix.length());
            if (endPos != std::string::npos) {
                std::string var = templateXml.substr(pos + prefix.length(), 
                                                      endPos - pos - prefix.length());
                if (seen.find(var) == seen.end()) {
                    variables.push_back(var);
                    seen.insert(var);
                }
                pos = endPos + suffix.length();
            } else {
                break;
            }
        }
        
        return variables;
    }
};

// ============================================================================
// v4.0.0: XML Comparison Utilities
// ============================================================================

struct ComparisonResult {
    bool equal{true};
    std::vector<std::string> differences;
    
    void addDifference(const std::string& diff) {
        equal = false;
        differences.push_back(diff);
    }
    
    [[nodiscard]] std::string summary() const {
        if (equal) return "Documents are equal";
        
        std::ostringstream oss;
        oss << "Found " << differences.size() << " difference(s):\n";
        for (size_t i = 0; i < differences.size() && i < 10; ++i) {
            oss << "  - " << differences[i] << "\n";
        }
        if (differences.size() > 10) {
            oss << "  ... and " << (differences.size() - 10) << " more\n";
        }
        return oss.str();
    }
};

struct XmlCompareOptions {
    bool ignoreWhitespace = true;
    bool ignoreComments = false;
    bool ignoreAttributeOrder = true;
    bool ignoreNamespacePrefix = false;
};

class XmlComparator {
public:
    using Options = XmlCompareOptions;
    
    [[nodiscard]] static ComparisonResult 
    compare(const XmlDocument& doc1, const XmlDocument& doc2, 
            XmlCompareOptions options = XmlCompareOptions{}) {
        ComparisonResult result;
        
        // Compare XML declarations
        if (doc1.version() != doc2.version()) {
            result.addDifference("Version differs: '" + doc1.version() + 
                                 "' vs '" + doc2.version() + "'");
        }
        
        if (doc1.encoding() != doc2.encoding()) {
            result.addDifference("Encoding differs: '" + doc1.encoding() + 
                                 "' vs '" + doc2.encoding() + "'");
        }
        
        // Compare root elements
        if (doc1.hasRoot() != doc2.hasRoot()) {
            result.addDifference("Root element presence differs");
            return result;
        }
        
        if (doc1.hasRoot()) {
            compareElements(doc1.root(), doc2.root(), "/", options, result);
        }
        
        return result;
    }
    
private:
    static std::vector<std::shared_ptr<XmlElement>> 
    getElementChildren(const std::shared_ptr<XmlElement>& elem) {
        std::vector<std::shared_ptr<XmlElement>> result;
        for (const auto& child : elem->children()) {
            if (child->type() == NodeType::Element) {
                result.push_back(std::static_pointer_cast<XmlElement>(child));
            }
        }
        return result;
    }
    
    static void compareElements(const std::shared_ptr<XmlElement>& e1,
                                const std::shared_ptr<XmlElement>& e2,
                                const std::string& path,
                                const XmlCompareOptions& options,
                                ComparisonResult& result) {
        if (!e1 && !e2) return;
        if (!e1 || !e2) {
            result.addDifference(path + ": Element missing in one document");
            return;
        }
        
        // Compare tag names
        if (e1->tag() != e2->tag()) {
            result.addDifference(path + ": Tag differs: '" + e1->tag() + 
                                 "' vs '" + e2->tag() + "'");
            return;
        }
        
        std::string currentPath = path + e1->tag();
        
        // Compare attributes
        auto attrs1 = e1->attributes();
        auto attrs2 = e2->attributes();
        
        for (const auto& [name, value] : attrs1) {
            auto it = attrs2.find(name);
            if (it == attrs2.end()) {
                result.addDifference(currentPath + "/@" + name + ": Missing in second document");
            } else if (it->second != value) {
                result.addDifference(currentPath + "/@" + name + ": Value differs: '" + 
                                     value + "' vs '" + it->second + "'");
            }
        }
        
        for (const auto& [name, value] : attrs2) {
            if (attrs1.find(name) == attrs1.end()) {
                result.addDifference(currentPath + "/@" + name + ": Missing in first document");
            }
        }
        
        // Compare child elements
        auto children1 = getElementChildren(e1);
        auto children2 = getElementChildren(e2);
        
        size_t maxChildren = std::max(children1.size(), children2.size());
        for (size_t i = 0; i < maxChildren; ++i) {
            if (i >= children1.size()) {
                result.addDifference(currentPath + "/[" + std::to_string(i) + 
                                     "]: Extra element in second document");
            } else if (i >= children2.size()) {
                result.addDifference(currentPath + "/[" + std::to_string(i) + 
                                     "]: Extra element in first document");
            } else {
                compareElements(children1[i], children2[i], 
                               currentPath + "/", options, result);
            }
        }
        
        // Compare text content
        std::string text1 = options.ignoreWhitespace ? 
                            normalizeWhitespace(e1->getText()) : e1->getText();
        std::string text2 = options.ignoreWhitespace ? 
                            normalizeWhitespace(e2->getText()) : e2->getText();
        
        if (text1 != text2) {
            result.addDifference(currentPath + "/text(): Content differs");
        }
    }
};

// ============================================================================
// v4.0.0: Document Snapshot (State Preservation)
// ============================================================================

class DocumentSnapshot {
private:
    std::string serialized_;
    std::chrono::system_clock::time_point timestamp_;
    std::string name_;
    
public:
    DocumentSnapshot(const XmlDocument& doc, std::string name = "")
        : serialized_(doc.serialize()), 
          timestamp_(std::chrono::system_clock::now()),
          name_(std::move(name)) {}
    
    [[nodiscard]] Result<XmlDocument> restore() const {
        return XmlDocument::parse(serialized_);
    }
    
    [[nodiscard]] const std::string& name() const { return name_; }
    [[nodiscard]] std::chrono::system_clock::time_point timestamp() const { return timestamp_; }
    [[nodiscard]] size_t size() const { return serialized_.size(); }
};

class SnapshotManager {
private:
    std::vector<DocumentSnapshot> snapshots_;
    size_t maxSnapshots_{10};
    mutable std::mutex mutex_;
    
public:
    void createSnapshot(const XmlDocument& doc, const std::string& name = "") {
        std::lock_guard<std::mutex> lock(mutex_);
        snapshots_.emplace_back(doc, name);
        
        while (snapshots_.size() > maxSnapshots_) {
            snapshots_.erase(snapshots_.begin());
        }
    }
    
    [[nodiscard]] Result<XmlDocument> restoreSnapshot(size_t index) {
        std::lock_guard<std::mutex> lock(mutex_);
        if (index >= snapshots_.size()) {
            return XmlError(ErrorCode::InvalidOperation, "Snapshot index out of range");
        }
        return snapshots_[index].restore();
    }
    
    [[nodiscard]] Result<XmlDocument> restoreLatest() {
        std::lock_guard<std::mutex> lock(mutex_);
        if (snapshots_.empty()) {
            return XmlError(ErrorCode::InvalidOperation, "No snapshots available");
        }
        return snapshots_.back().restore();
    }
    
    [[nodiscard]] size_t count() const {
        std::lock_guard<std::mutex> lock(mutex_);
        return snapshots_.size();
    }
    
    void clear() {
        std::lock_guard<std::mutex> lock(mutex_);
        snapshots_.clear();
    }
    
    void setMaxSnapshots(size_t max) { maxSnapshots_ = max; }
    
    [[nodiscard]] std::vector<std::pair<std::string, size_t>> listSnapshots() const {
        std::lock_guard<std::mutex> lock(mutex_);
        std::vector<std::pair<std::string, size_t>> list;
        for (const auto& snapshot : snapshots_) {
            list.emplace_back(snapshot.name(), snapshot.size());
        }
        return list;
    }
};

// ============================================================================
// v4.0.0: Memory Usage Tracking
// ============================================================================

struct MemoryStats {
    size_t elementCount{0};
    size_t textNodeCount{0};
    size_t attributeCount{0};
    size_t totalStringBytes{0};
    size_t estimatedTotalBytes{0};
    
    [[nodiscard]] std::string toString() const {
        std::ostringstream oss;
        oss << "Memory Statistics:\n";
        oss << "  Elements: " << elementCount << "\n";
        oss << "  Text Nodes: " << textNodeCount << "\n";
        oss << "  Attributes: " << attributeCount << "\n";
        oss << "  String Data: " << totalStringBytes << " bytes\n";
        oss << "  Estimated Total: " << estimatedTotalBytes << " bytes\n";
        return oss.str();
    }
};

class MemoryAnalyzer {
public:
    [[nodiscard]] static MemoryStats analyze(const XmlDocument& doc) {
        MemoryStats stats;
        
        if (doc.hasRoot()) {
            analyzeElement(doc.root(), stats);
        }
        
        // Estimate overhead per element (~64 bytes for shared_ptr, vtable, etc.)
        stats.estimatedTotalBytes = stats.totalStringBytes + 
                                     (stats.elementCount * 64) +
                                     (stats.textNodeCount * 32) +
                                     (stats.attributeCount * 48);
        
        return stats;
    }
    
private:
    static void analyzeElement(const std::shared_ptr<XmlElement>& elem, MemoryStats& stats) {
        if (!elem) return;
        
        stats.elementCount++;
        stats.totalStringBytes += elem->tag().size();
        
        for (const auto& [name, value] : elem->attributes()) {
            stats.attributeCount++;
            stats.totalStringBytes += name.size() + value.size();
        }
        
        for (const auto& child : elem->children()) {
            switch (child->type()) {
                case NodeType::Element:
                    analyzeElement(std::static_pointer_cast<XmlElement>(child), stats);
                    break;
                case NodeType::Text:
                    stats.textNodeCount++;
                    stats.totalStringBytes += 
                        std::static_pointer_cast<XmlText>(child)->content().size();
                    break;
                case NodeType::CData:
                    stats.textNodeCount++;
                    stats.totalStringBytes += 
                        std::static_pointer_cast<XmlCData>(child)->content().size();
                    break;
                default:
                    break;
            }
        }
    }
};

// ============================================================================
// v4.0.0: XPath Axis Support
// ============================================================================

namespace xpath_axis {

inline std::vector<std::shared_ptr<XmlElement>> 
getElementChildren(const std::shared_ptr<XmlElement>& elem) {
    std::vector<std::shared_ptr<XmlElement>> result;
    if (!elem) return result;
    for (const auto& child : elem->children()) {
        if (child->type() == NodeType::Element) {
            result.push_back(std::static_pointer_cast<XmlElement>(child));
        }
    }
    return result;
}

inline std::shared_ptr<XmlElement> getParentElement(const std::shared_ptr<XmlElement>& elem) {
    if (!elem) return nullptr;
    auto parentWeak = elem->parent();
    auto parentNode = parentWeak.lock();
    if (parentNode && parentNode->type() == NodeType::Element) {
        return std::static_pointer_cast<XmlElement>(parentNode);
    }
    return nullptr;
}

[[nodiscard]] inline std::shared_ptr<XmlElement> 
parent(const std::shared_ptr<XmlElement>& elem) {
    return getParentElement(elem);
}

[[nodiscard]] inline std::vector<std::shared_ptr<XmlElement>> 
ancestors(const std::shared_ptr<XmlElement>& elem) {
    std::vector<std::shared_ptr<XmlElement>> result;
    auto current = getParentElement(elem);
    while (current) {
        result.push_back(current);
        current = getParentElement(current);
    }
    return result;
}

[[nodiscard]] inline std::vector<std::shared_ptr<XmlElement>> 
siblings(const std::shared_ptr<XmlElement>& elem) {
    std::vector<std::shared_ptr<XmlElement>> result;
    auto p = getParentElement(elem);
    if (!p) return result;
    
    for (const auto& child : getElementChildren(p)) {
        if (child.get() != elem.get()) {
            result.push_back(child);
        }
    }
    return result;
}

[[nodiscard]] inline std::vector<std::shared_ptr<XmlElement>> 
precedingSiblings(const std::shared_ptr<XmlElement>& elem) {
    std::vector<std::shared_ptr<XmlElement>> result;
    auto p = getParentElement(elem);
    if (!p) return result;
    
    for (const auto& child : getElementChildren(p)) {
        if (child.get() == elem.get()) break;
        result.push_back(child);
    }
    return result;
}

[[nodiscard]] inline std::vector<std::shared_ptr<XmlElement>> 
followingSiblings(const std::shared_ptr<XmlElement>& elem) {
    std::vector<std::shared_ptr<XmlElement>> result;
    auto p = getParentElement(elem);
    if (!p) return result;
    
    bool found = false;
    for (const auto& child : getElementChildren(p)) {
        if (found) {
            result.push_back(child);
        } else if (child.get() == elem.get()) {
            found = true;
        }
    }
    return result;
}

[[nodiscard]] inline std::vector<std::shared_ptr<XmlElement>> 
descendants(const std::shared_ptr<XmlElement>& elem) {
    std::vector<std::shared_ptr<XmlElement>> result;
    if (!elem) return result;
    
    std::function<void(const std::shared_ptr<XmlElement>&)> collect = 
        [&](const std::shared_ptr<XmlElement>& e) {
            for (const auto& child : getElementChildren(e)) {
                result.push_back(child);
                collect(child);
            }
        };
    
    collect(elem);
    return result;
}

} // namespace xpath_axis

// ============================================================================
// v4.0.0: Enhanced Namespace Management
// ============================================================================

class NamespaceManager {
private:
    std::map<std::string, std::string> prefixToUri_;
    std::map<std::string, std::string> uriToPrefix_;
    
public:
    void registerNamespace(const std::string& prefix, const std::string& uri) {
        prefixToUri_[prefix] = uri;
        uriToPrefix_[uri] = prefix;
    }
    
    void unregisterNamespace(const std::string& prefix) {
        auto it = prefixToUri_.find(prefix);
        if (it != prefixToUri_.end()) {
            uriToPrefix_.erase(it->second);
            prefixToUri_.erase(it);
        }
    }
    
    [[nodiscard]] std::optional<std::string> getUri(const std::string& prefix) const {
        auto it = prefixToUri_.find(prefix);
        return it != prefixToUri_.end() ? std::optional<std::string>(it->second) : std::nullopt;
    }
    
    [[nodiscard]] std::optional<std::string> getPrefix(const std::string& uri) const {
        auto it = uriToPrefix_.find(uri);
        return it != uriToPrefix_.end() ? std::optional<std::string>(it->second) : std::nullopt;
    }
    
    [[nodiscard]] std::string resolveQName(const std::string& qname) const {
        size_t colonPos = qname.find(':');
        if (colonPos == std::string::npos) return qname;
        
        std::string prefix = qname.substr(0, colonPos);
        std::string localName = qname.substr(colonPos + 1);
        
        auto uri = getUri(prefix);
        return uri ? "{" + *uri + "}" + localName : qname;
    }
    
    [[nodiscard]] std::map<std::string, std::string> getAllNamespaces() const {
        return prefixToUri_;
    }
    
    void clear() {
        prefixToUri_.clear();
        uriToPrefix_.clear();
    }
    
    static NamespaceManager extractFromDocument(const XmlDocument& doc) {
        NamespaceManager mgr;
        
        if (doc.hasRoot()) {
            extractFromElement(doc.root(), mgr);
        }
        
        return mgr;
    }
    
private:
    static void extractFromElement(const std::shared_ptr<XmlElement>& elem, 
                                    NamespaceManager& mgr) {
        for (const auto& [name, value] : elem->attributes()) {
            if (name == "xmlns") {
                mgr.registerNamespace("", value);
            } else if (name.starts_with("xmlns:")) {
                std::string prefix = name.substr(6);
                mgr.registerNamespace(prefix, value);
            }
        }
        
        for (const auto& child : elem->children()) {
            if (child->type() == NodeType::Element) {
                extractFromElement(std::static_pointer_cast<XmlElement>(child), mgr);
            }
        }
    }
};

// ============================================================================
// v4.0.0: Whitespace Handling Modes
// ============================================================================

enum class WhitespaceMode {
    Preserve,       // Keep all whitespace as-is
    Normalize,      // Normalize sequences to single space
    Collapse,       // Remove leading/trailing, normalize internal
    Strip           // Remove all whitespace-only text nodes
};

// ============================================================================
// v4.0.0: Base64 Encoding/Decoding Utilities
// ============================================================================

namespace encoding {

class Base64 {
private:
    static constexpr char ALPHABET[] = 
        "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    
public:
    [[nodiscard]] static std::string encode(const std::string& input) {
        std::string output;
        output.reserve(((input.size() + 2) / 3) * 4);
        
        size_t i = 0;
        while (i < input.size()) {
            uint32_t octet_a = i < input.size() ? static_cast<unsigned char>(input[i++]) : 0;
            uint32_t octet_b = i < input.size() ? static_cast<unsigned char>(input[i++]) : 0;
            uint32_t octet_c = i < input.size() ? static_cast<unsigned char>(input[i++]) : 0;
            
            uint32_t triple = (octet_a << 16) + (octet_b << 8) + octet_c;
            
            output += ALPHABET[(triple >> 18) & 0x3F];
            output += ALPHABET[(triple >> 12) & 0x3F];
            output += (i > input.size() + 1) ? '=' : ALPHABET[(triple >> 6) & 0x3F];
            output += (i > input.size()) ? '=' : ALPHABET[triple & 0x3F];
        }
        
        return output;
    }
    
    [[nodiscard]] static std::string decode(const std::string& input) {
        auto decodeChar = [](char c) -> int {
            if (c >= 'A' && c <= 'Z') return c - 'A';
            if (c >= 'a' && c <= 'z') return c - 'a' + 26;
            if (c >= '0' && c <= '9') return c - '0' + 52;
            if (c == '+') return 62;
            if (c == '/') return 63;
            return -1;
        };
        
        std::string output;
        output.reserve((input.size() * 3) / 4);
        
        std::vector<int> buffer;
        for (char c : input) {
            if (c == '=') break;
            int val = decodeChar(c);
            if (val >= 0) buffer.push_back(val);
        }
        
        for (size_t i = 0; i + 1 < buffer.size(); i += 4) {
            uint32_t triple = (buffer[i] << 18);
            if (i + 1 < buffer.size()) triple += (buffer[i + 1] << 12);
            if (i + 2 < buffer.size()) triple += (buffer[i + 2] << 6);
            if (i + 3 < buffer.size()) triple += buffer[i + 3];
            
            output += static_cast<char>((triple >> 16) & 0xFF);
            if (i + 2 < buffer.size()) output += static_cast<char>((triple >> 8) & 0xFF);
            if (i + 3 < buffer.size()) output += static_cast<char>(triple & 0xFF);
        }
        
        return output;
    }
};

} // namespace encoding

// ============================================================================
// v4.0.0: Simple XOR Encryption (for basic obfuscation)
// ============================================================================

namespace crypto {

class XorCipher {
public:
    [[nodiscard]] static std::string encrypt(const std::string& plaintext, 
                                              const std::string& key) {
        if (key.empty()) return plaintext;
        
        std::string result;
        result.reserve(plaintext.size());
        
        for (size_t i = 0; i < plaintext.size(); ++i) {
            result += static_cast<char>(plaintext[i] ^ key[i % key.size()]);
        }
        
        return result;
    }
    
    [[nodiscard]] static std::string decrypt(const std::string& ciphertext, 
                                              const std::string& key) {
        return encrypt(ciphertext, key);  // XOR is symmetric
    }
    
    [[nodiscard]] static std::string encryptBase64(const std::string& plaintext,
                                                    const std::string& key) {
        return encoding::Base64::encode(encrypt(plaintext, key));
    }
    
    [[nodiscard]] static std::string decryptBase64(const std::string& ciphertext,
                                                    const std::string& key) {
        return decrypt(encoding::Base64::decode(ciphertext), key);
    }
};

// Simple hash function (DJB2 algorithm)
class SimpleHash {
public:
    [[nodiscard]] static uint64_t hash(const std::string& input) {
        uint64_t hash = 5381;
        for (char c : input) {
            hash = ((hash << 5) + hash) + static_cast<unsigned char>(c);
        }
        return hash;
    }
    
    [[nodiscard]] static std::string hashHex(const std::string& input) {
        uint64_t h = hash(input);
        std::ostringstream oss;
        oss << std::hex << std::setfill('0') << std::setw(16) << h;
        return oss.str();
    }
};

} // namespace crypto

// ============================================================================
// v4.0.0: Document Hashing and Signatures
// ============================================================================

class DocumentSigner {
public:
    struct Signature {
        std::string documentHash;
        std::string timestamp;
        std::string algorithm{"DJB2"};
        
        [[nodiscard]] std::string toXml() const {
            std::ostringstream oss;
            oss << "<Signature>\n";
            oss << "  <Hash algorithm=\"" << algorithm << "\">" << documentHash << "</Hash>\n";
            oss << "  <Timestamp>" << timestamp << "</Timestamp>\n";
            oss << "</Signature>";
            return oss.str();
        }
    };
    
    [[nodiscard]] static Signature sign(const XmlDocument& doc) {
        Signature sig;
        std::string content = doc.serialize();
        sig.documentHash = crypto::SimpleHash::hashHex(content);
        
        auto now = std::chrono::system_clock::now();
        auto time = std::chrono::system_clock::to_time_t(now);
        std::ostringstream oss;
        oss << std::put_time(std::gmtime(&time), "%Y-%m-%dT%H:%M:%SZ");
        sig.timestamp = oss.str();
        
        return sig;
    }
    
    [[nodiscard]] static bool verify(const XmlDocument& doc, const Signature& sig) {
        std::string content = doc.serialize();
        std::string currentHash = crypto::SimpleHash::hashHex(content);
        return currentHash == sig.documentHash;
    }
};

// ============================================================================
// v4.0.0: Element Path Tracking
// ============================================================================

class PathTracker {
public:
    [[nodiscard]] static std::string getPath(const std::shared_ptr<XmlElement>& elem) {
        if (!elem) return "";
        
        std::vector<std::string> parts;
        auto current = elem;
        
        while (current) {
            std::string part = current->tag();
            
            // Add index if there are siblings with same tag
            auto parent = current->parent().lock();
            if (parent && parent->type() == NodeType::Element) {
                auto parentElem = std::static_pointer_cast<XmlElement>(parent);
                int index = 1;
                int sameTagCount = 0;
                
                for (const auto& child : parentElem->children()) {
                    if (child->type() == NodeType::Element) {
                        auto childElem = std::static_pointer_cast<XmlElement>(child);
                        if (childElem->tag() == current->tag()) {
                            sameTagCount++;
                            if (childElem.get() == current.get()) {
                                index = sameTagCount;
                            }
                        }
                    }
                }
                
                if (sameTagCount > 1) {
                    part += "[" + std::to_string(index) + "]";
                }
            }
            
            parts.push_back(part);
            
            auto parentWeak = current->parent();
            auto parentNode = parentWeak.lock();
            if (parentNode && parentNode->type() == NodeType::Element) {
                current = std::static_pointer_cast<XmlElement>(parentNode);
            } else {
                current = nullptr;
            }
        }
        
        std::reverse(parts.begin(), parts.end());
        
        std::string path = "/";
        for (size_t i = 0; i < parts.size(); ++i) {
            if (i > 0) path += "/";
            path += parts[i];
        }
        
        return path;
    }
};

// ============================================================================
// v4.0.0: Lazy/Deferred Parsing
// ============================================================================

class LazyDocument {
private:
    std::string source_;
    mutable std::optional<XmlDocument> parsed_;
    mutable std::mutex mutex_;
    
public:
    explicit LazyDocument(std::string source) : source_(std::move(source)) {}
    
    [[nodiscard]] const XmlDocument& get() const {
        std::lock_guard<std::mutex> lock(mutex_);
        if (!parsed_) {
            auto result = XmlDocument::parse(source_);
            if (result) {
                parsed_ = std::move(*result);
            } else {
                parsed_ = XmlDocument();
            }
        }
        return *parsed_;
    }
    
    [[nodiscard]] bool isParsed() const {
        std::lock_guard<std::mutex> lock(mutex_);
        return parsed_.has_value();
    }
    
    void invalidate() {
        std::lock_guard<std::mutex> lock(mutex_);
        parsed_.reset();
    }
    
    [[nodiscard]] size_t sourceSize() const { return source_.size(); }
};

// ============================================================================
// v4.0.0: XML Catalog for URI Resolution
// ============================================================================

class XmlCatalog {
private:
    std::map<std::string, std::string> publicIds_;
    std::map<std::string, std::string> systemIds_;
    std::map<std::string, std::string> uriMappings_;
    
public:
    void addPublicId(const std::string& publicId, const std::string& uri) {
        publicIds_[publicId] = uri;
    }
    
    void addSystemId(const std::string& systemId, const std::string& uri) {
        systemIds_[systemId] = uri;
    }
    
    void addUriMapping(const std::string& from, const std::string& to) {
        uriMappings_[from] = to;
    }
    
    [[nodiscard]] std::optional<std::string> resolvePublic(const std::string& publicId) const {
        auto it = publicIds_.find(publicId);
        return it != publicIds_.end() ? std::optional<std::string>(it->second) : std::nullopt;
    }
    
    [[nodiscard]] std::optional<std::string> resolveSystem(const std::string& systemId) const {
        auto it = systemIds_.find(systemId);
        return it != systemIds_.end() ? std::optional<std::string>(it->second) : std::nullopt;
    }
    
    [[nodiscard]] std::optional<std::string> resolveUri(const std::string& uri) const {
        auto it = uriMappings_.find(uri);
        return it != uriMappings_.end() ? std::optional<std::string>(it->second) : std::nullopt;
    }
    
    [[nodiscard]] std::string resolve(const std::string& identifier) const {
        if (auto result = resolvePublic(identifier)) return *result;
        if (auto result = resolveSystem(identifier)) return *result;
        if (auto result = resolveUri(identifier)) return *result;
        return identifier;
    }
    
    void clear() {
        publicIds_.clear();
        systemIds_.clear();
        uriMappings_.clear();
    }
};

// ============================================================================
// v4.0.0: Batch Document Processing
// ============================================================================

class BatchProcessor {
public:
    using DocumentProcessor = std::function<void(XmlDocument&, const std::string& filename)>;
    using ErrorHandler = std::function<void(const std::string& filename, const std::string& error)>;
    
    struct BatchResult {
        size_t totalFiles{0};
        size_t successCount{0};
        size_t errorCount{0};
        std::vector<std::string> errors;
        std::chrono::milliseconds duration{0};
    };
    
    [[nodiscard]] static BatchResult processFiles(
        const std::vector<std::string>& filePaths,
        DocumentProcessor processor,
        ErrorHandler errorHandler = nullptr) {
        
        BatchResult result;
        result.totalFiles = filePaths.size();
        
        auto startTime = std::chrono::steady_clock::now();
        
        for (const auto& path : filePaths) {
            try {
                std::string content = io::readFile(path);
                auto parseResult = XmlDocument::parse(content);
                
                if (parseResult) {
                    processor(*parseResult, path);
                    result.successCount++;
                } else {
                    std::string error = "Parse error: " + parseResult.error().message;
                    result.errors.push_back(path + ": " + error);
                    result.errorCount++;
                    if (errorHandler) errorHandler(path, error);
                }
            } catch (const std::exception& e) {
                std::string error = e.what();
                result.errors.push_back(path + ": " + error);
                result.errorCount++;
                if (errorHandler) errorHandler(path, error);
            }
        }
        
        auto endTime = std::chrono::steady_clock::now();
        result.duration = std::chrono::duration_cast<std::chrono::milliseconds>(endTime - startTime);
        
        return result;
    }
    
    [[nodiscard]] static BatchResult processStrings(
        const std::vector<std::pair<std::string, std::string>>& documents,  // name, content
        DocumentProcessor processor,
        ErrorHandler errorHandler = nullptr) {
        
        BatchResult result;
        result.totalFiles = documents.size();
        
        auto startTime = std::chrono::steady_clock::now();
        
        for (const auto& [name, content] : documents) {
            try {
                auto parseResult = XmlDocument::parse(content);
                
                if (parseResult) {
                    processor(*parseResult, name);
                    result.successCount++;
                } else {
                    std::string error = "Parse error: " + parseResult.error().message;
                    result.errors.push_back(name + ": " + error);
                    result.errorCount++;
                    if (errorHandler) errorHandler(name, error);
                }
            } catch (const std::exception& e) {
                std::string error = e.what();
                result.errors.push_back(name + ": " + error);
                result.errorCount++;
                if (errorHandler) errorHandler(name, error);
            }
        }
        
        auto endTime = std::chrono::steady_clock::now();
        result.duration = std::chrono::duration_cast<std::chrono::milliseconds>(endTime - startTime);
        
        return result;
    }
};

// ============================================================================
// v4.0.0: Custom Validation Callbacks
// ============================================================================

class ValidationCallbacks {
public:
    using ElementValidator = std::function<bool(const std::shared_ptr<XmlElement>&, std::string& error)>;
    using AttributeValidator = std::function<bool(const std::string& name, const std::string& value, std::string& error)>;
    using TextValidator = std::function<bool(const std::string& text, std::string& error)>;
    
private:
    std::map<std::string, ElementValidator> elementValidators_;
    std::map<std::string, AttributeValidator> attributeValidators_;
    TextValidator textValidator_;
    
public:
    void addElementValidator(const std::string& tagName, ElementValidator validator) {
        elementValidators_[tagName] = std::move(validator);
    }
    
    void addAttributeValidator(const std::string& attrName, AttributeValidator validator) {
        attributeValidators_[attrName] = std::move(validator);
    }
    
    void setTextValidator(TextValidator validator) {
        textValidator_ = std::move(validator);
    }
    
    [[nodiscard]] std::vector<std::string> validate(const XmlDocument& doc) const {
        std::vector<std::string> errors;
        
        if (doc.hasRoot()) {
            validateElement(doc.root(), errors);
        }
        
        return errors;
    }
    
private:
    void validateElement(const std::shared_ptr<XmlElement>& elem, 
                         std::vector<std::string>& errors) const {
        // Validate element
        auto elemIt = elementValidators_.find(elem->tag());
        if (elemIt != elementValidators_.end()) {
            std::string error;
            if (!elemIt->second(elem, error)) {
                errors.push_back("Element <" + elem->tag() + ">: " + error);
            }
        }
        
        // Validate attributes
        for (const auto& [name, value] : elem->attributes()) {
            auto attrIt = attributeValidators_.find(name);
            if (attrIt != attributeValidators_.end()) {
                std::string error;
                if (!attrIt->second(name, value, error)) {
                    errors.push_back("Attribute @" + name + ": " + error);
                }
            }
        }
        
        // Validate text content
        if (textValidator_) {
            std::string text = elem->getText();
            if (!text.empty()) {
                std::string error;
                if (!textValidator_(text, error)) {
                    errors.push_back("Text in <" + elem->tag() + ">: " + error);
                }
            }
        }
        
        // Recurse into children
        for (const auto& child : elem->children()) {
            if (child->type() == NodeType::Element) {
                validateElement(std::static_pointer_cast<XmlElement>(child), errors);
            }
        }
    }
};

// ============================================================================
// v4.0.0: Document Normalization
// ============================================================================

struct NormalizerOptions {
    bool mergeAdjacentText = true;
    bool removeEmptyTextNodes = true;
    bool removeComments = false;
    bool sortAttributes = false;
    WhitespaceMode whitespaceMode = WhitespaceMode::Normalize;
};

class DocumentNormalizer {
public:
    using Options = NormalizerOptions;
    
    static void normalize(XmlDocument& doc, NormalizerOptions options = NormalizerOptions{}) {
        if (doc.hasRoot()) {
            normalizeElement(doc.root(), options);
        }
    }
    
private:
    static void normalizeElement(std::shared_ptr<XmlElement> elem, const NormalizerOptions& options) {
        // Process children
        std::vector<std::shared_ptr<XmlNode>> newChildren;
        std::shared_ptr<XmlText> pendingText;
        
        for (const auto& child : elem->children()) {
            if (child->type() == NodeType::Text) {
                auto textNode = std::static_pointer_cast<XmlText>(child);
                std::string content = processWhitespace(textNode->content(), options.whitespaceMode);
                
                if (options.removeEmptyTextNodes && content.empty()) {
                    continue;
                }
                
                if (options.mergeAdjacentText && pendingText) {
                    pendingText->setContent(pendingText->content() + content);
                } else {
                    pendingText = std::make_shared<XmlText>(content);
                    newChildren.push_back(pendingText);
                }
            } else if (child->type() == NodeType::Comment && options.removeComments) {
                continue;
            } else {
                pendingText = nullptr;
                
                if (child->type() == NodeType::Element) {
                    normalizeElement(std::static_pointer_cast<XmlElement>(child), options);
                }
                
                newChildren.push_back(child);
            }
        }
        
        // Replace children
        elem->clearChildren();
        for (const auto& child : newChildren) {
            elem->appendChild(child);
        }
    }
    
    [[nodiscard]] static std::string processWhitespace(const std::string& text, WhitespaceMode mode) {
        switch (mode) {
            case WhitespaceMode::Preserve:
                return text;
                
            case WhitespaceMode::Normalize: {
                std::string result;
                bool lastWasSpace = false;
                for (char c : text) {
                    if (std::isspace(static_cast<unsigned char>(c))) {
                        if (!lastWasSpace) {
                            result += ' ';
                            lastWasSpace = true;
                        }
                    } else {
                        result += c;
                        lastWasSpace = false;
                    }
                }
                return result;
            }
            
            case WhitespaceMode::Collapse: {
                std::string result;
                bool lastWasSpace = false;
                bool started = false;
                
                for (char c : text) {
                    if (std::isspace(static_cast<unsigned char>(c))) {
                        if (started && !lastWasSpace) {
                            result += ' ';
                            lastWasSpace = true;
                        }
                    } else {
                        result += c;
                        lastWasSpace = false;
                        started = true;
                    }
                }
                
                // Remove trailing space
                if (!result.empty() && result.back() == ' ') {
                    result.pop_back();
                }
                
                return result;
            }
            
            case WhitespaceMode::Strip: {
                std::string result;
                for (char c : text) {
                    if (!std::isspace(static_cast<unsigned char>(c))) {
                        result += c;
                    }
                }
                return result;
            }
        }
        
        return text;
    }
};

// ============================================================================
// v4.0.0: Element Iterator for Range-Based Loops
// ============================================================================

class ElementIterator {
public:
    class Iterator {
    private:
        std::vector<std::shared_ptr<XmlElement>> elements_;
        size_t index_;
        
    public:
        Iterator(std::vector<std::shared_ptr<XmlElement>> elements, size_t index)
            : elements_(std::move(elements)), index_(index) {}
        
        Iterator& operator++() { ++index_; return *this; }
        bool operator!=(const Iterator& other) const { return index_ != other.index_; }
        std::shared_ptr<XmlElement> operator*() const { return elements_[index_]; }
    };
    
private:
    std::vector<std::shared_ptr<XmlElement>> elements_;
    
public:
    explicit ElementIterator(const std::shared_ptr<XmlElement>& root, bool recursive = true) {
        if (root) {
            collect(root, recursive);
        }
    }
    
    [[nodiscard]] Iterator begin() { return Iterator(elements_, 0); }
    [[nodiscard]] Iterator end() { return Iterator(elements_, elements_.size()); }
    [[nodiscard]] size_t size() const { return elements_.size(); }
    
private:
    void collect(const std::shared_ptr<XmlElement>& elem, bool recursive) {
        elements_.push_back(elem);
        if (recursive) {
            for (const auto& child : elem->children()) {
                if (child->type() == NodeType::Element) {
                    collect(std::static_pointer_cast<XmlElement>(child), true);
                }
            }
        }
    }
};

// ============================================================================
// v4.0.0: Enhanced Document Statistics
// ============================================================================

struct EnhancedStatistics {
    // Basic counts
    size_t elementCount{0};
    size_t textNodeCount{0};
    size_t attributeCount{0};
    size_t commentCount{0};
    size_t cdataCount{0};
    size_t piCount{0};
    
    // Depth analysis
    size_t maxDepth{0};
    double avgDepth{0.0};
    
    // Size metrics
    size_t totalTextLength{0};
    size_t totalAttributeLength{0};
    size_t estimatedMemory{0};
    
    // Tag frequency
    std::map<std::string, size_t> tagFrequency;
    std::map<std::string, size_t> attributeFrequency;
    
    // Unique counts
    size_t uniqueTags{0};
    size_t uniqueAttributes{0};
    
    [[nodiscard]] std::string toString() const {
        std::ostringstream oss;
        oss << "Enhanced Document Statistics:\n";
        oss << "  Elements: " << elementCount << "\n";
        oss << "  Text Nodes: " << textNodeCount << "\n";
        oss << "  Attributes: " << attributeCount << "\n";
        oss << "  Comments: " << commentCount << "\n";
        oss << "  CDATA Sections: " << cdataCount << "\n";
        oss << "  Processing Instructions: " << piCount << "\n";
        oss << "  Max Depth: " << maxDepth << "\n";
        oss << "  Avg Depth: " << std::fixed << std::setprecision(2) << avgDepth << "\n";
        oss << "  Unique Tags: " << uniqueTags << "\n";
        oss << "  Unique Attributes: " << uniqueAttributes << "\n";
        oss << "  Total Text Length: " << totalTextLength << " chars\n";
        oss << "  Estimated Memory: " << estimatedMemory << " bytes\n";
        return oss.str();
    }
};

class EnhancedAnalyzer {
public:
    [[nodiscard]] static EnhancedStatistics analyze(const XmlDocument& doc) {
        EnhancedStatistics stats;
        
        if (doc.hasRoot()) {
            size_t totalDepth = 0;
            analyzeElement(doc.root(), 1, stats, totalDepth);
            
            if (stats.elementCount > 0) {
                stats.avgDepth = static_cast<double>(totalDepth) / stats.elementCount;
            }
        }
        
        stats.uniqueTags = stats.tagFrequency.size();
        stats.uniqueAttributes = stats.attributeFrequency.size();
        
        // Estimate memory
        stats.estimatedMemory = (stats.elementCount * 64) +
                                 (stats.textNodeCount * 32) +
                                 (stats.attributeCount * 48) +
                                 stats.totalTextLength +
                                 stats.totalAttributeLength;
        
        return stats;
    }
    
private:
    static void analyzeElement(const std::shared_ptr<XmlElement>& elem,
                               size_t depth,
                               EnhancedStatistics& stats,
                               size_t& totalDepth) {
        stats.elementCount++;
        stats.maxDepth = std::max(stats.maxDepth, depth);
        totalDepth += depth;
        
        stats.tagFrequency[elem->tag()]++;
        
        for (const auto& [name, value] : elem->attributes()) {
            stats.attributeCount++;
            stats.attributeFrequency[name]++;
            stats.totalAttributeLength += name.size() + value.size();
        }
        
        for (const auto& child : elem->children()) {
            switch (child->type()) {
                case NodeType::Element:
                    analyzeElement(std::static_pointer_cast<XmlElement>(child), 
                                   depth + 1, stats, totalDepth);
                    break;
                case NodeType::Text:
                    stats.textNodeCount++;
                    stats.totalTextLength += 
                        std::static_pointer_cast<XmlText>(child)->content().size();
                    break;
                case NodeType::Comment:
                    stats.commentCount++;
                    break;
                case NodeType::CData:
                    stats.cdataCount++;
                    stats.totalTextLength += 
                        std::static_pointer_cast<XmlCData>(child)->content().size();
                    break;
                case NodeType::ProcessingInstruction:
                    stats.piCount++;
                    break;
                default:
                    break;
            }
        }
    }
};

// ============================================================================
// v4.0.0: XInclude-Style File Inclusion
// ============================================================================

class XIncludeProcessor {
public:
    static Result<XmlDocument> process(const XmlDocument& doc, 
                                        const std::string& basePath = "") {
        if (!doc.hasRoot()) {
            return XmlError(ErrorCode::InvalidOperation, "Document has no root");
        }
        
        XmlDocument result = DocumentCloner::cloneDocument(doc);
        processElement(result.root(), basePath);
        return result;
    }
    
private:
    static void processElement(std::shared_ptr<XmlElement> elem, 
                               const std::string& basePath) {
        // Check for xi:include elements
        std::vector<std::pair<size_t, std::shared_ptr<XmlElement>>> replacements;
        
        size_t index = 0;
        for (const auto& child : elem->children()) {
            if (child->type() == NodeType::Element) {
                auto childElem = std::static_pointer_cast<XmlElement>(child);
                
                if (childElem->tag() == "xi:include" || childElem->tag() == "include") {
                    auto href = childElem->getAttribute("href");
                    if (href) {
                        std::string path = basePath.empty() ? *href : basePath + "/" + *href;
                        
                        try {
                            std::string content = io::readFile(path);
                            auto included = XmlDocument::parse(content);
                            
                            if (included && included->hasRoot()) {
                                replacements.emplace_back(index, included->root());
                            }
                        } catch (...) {
                            // Handle fallback if present
                            auto fallback = childElem->findAll("xi:fallback");
                            if (!fallback.empty() && !fallback[0]->children().empty()) {
                                // Use fallback content
                            }
                        }
                    }
                } else {
                    // Recurse into child elements
                    processElement(childElem, basePath);
                }
            }
            index++;
        }
        
        // Apply replacements in reverse order to maintain indices
        for (auto it = replacements.rbegin(); it != replacements.rend(); ++it) {
            elem->removeChild(it->first);
            elem->insertChild(it->first, it->second);
        }
    }
};

// ============================================================================
// v4.0.0: Profiling Timer
// ============================================================================

class ProfilingTimer {
private:
    std::chrono::steady_clock::time_point start_;
    std::string name_;
    bool stopped_{false};
    std::function<void(const std::string&, int64_t)> callback_;
    
public:
    explicit ProfilingTimer(std::string name = "Operation",
                           std::function<void(const std::string&, int64_t)> callback = nullptr)
        : start_(std::chrono::steady_clock::now()), 
          name_(std::move(name)),
          callback_(std::move(callback)) {}
    
    ~ProfilingTimer() {
        if (!stopped_) {
            stop();
        }
    }
    
    void stop() {
        if (stopped_) return;
        stopped_ = true;
        
        auto end = std::chrono::steady_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start_);
        
        if (callback_) {
            callback_(name_, duration.count());
        }
    }
    
    [[nodiscard]] int64_t elapsedMicroseconds() const {
        auto end = std::chrono::steady_clock::now();
        return std::chrono::duration_cast<std::chrono::microseconds>(end - start_).count();
    }
    
    [[nodiscard]] double elapsedMilliseconds() const {
        return elapsedMicroseconds() / 1000.0;
    }
    
    [[nodiscard]] const std::string& name() const { return name_; }
};

} // namespace xml

#endif // XML_FRAMEWORK_HPP