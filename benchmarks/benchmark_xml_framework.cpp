/**
 * @file benchmark_xml_framework.cpp
 * @brief Performance Benchmark Suite for W3C Object Oriented XML Framework v4.2.8
 * @author Bennie Shearer (retired)
 * @version 4.2.8
 * @date 2026-01-09
 * 
 * This benchmark suite measures performance characteristics across all major
 * operations including parsing, serialization, XPath queries, transformations,
 * and various document sizes.
 */

#include "../include/xml_framework.hpp"
#include <iostream>
#include <iomanip>
#include <chrono>
#include <vector>
#include <numeric>
#include <algorithm>
#include <random>
#include <sstream>
#include <cmath>

using namespace xml;

// ============================================================================
// Benchmark Infrastructure
// ============================================================================

struct BenchmarkResult {
    std::string name;
    double avgTimeMs;
    double minTimeMs;
    double maxTimeMs;
    double stdDevMs;
    size_t iterations;
    double opsPerSecond;
    size_t dataSize{0};
    double mbPerSecond{0.0};
};

class BenchmarkTimer {
private:
    std::chrono::high_resolution_clock::time_point start_;
    
public:
    BenchmarkTimer() : start_(std::chrono::high_resolution_clock::now()) {}
    
    double elapsedMs() const {
        auto end = std::chrono::high_resolution_clock::now();
        return std::chrono::duration<double, std::milli>(end - start_).count();
    }
    
    void reset() {
        start_ = std::chrono::high_resolution_clock::now();
    }
};

template<typename Func>
BenchmarkResult runBenchmark(const std::string& name, Func&& func, 
                              size_t iterations = 100, size_t warmup = 5) {
    std::vector<double> times;
    times.reserve(iterations);
    
    // Warmup runs
    for (size_t i = 0; i < warmup; ++i) {
        func();
    }
    
    // Measured runs
    for (size_t i = 0; i < iterations; ++i) {
        BenchmarkTimer timer;
        func();
        times.push_back(timer.elapsedMs());
    }
    
    // Calculate statistics
    double sum = std::accumulate(times.begin(), times.end(), 0.0);
    double avg = sum / times.size();
    double minTime = *std::min_element(times.begin(), times.end());
    double maxTime = *std::max_element(times.begin(), times.end());
    
    double sqSum = 0.0;
    for (double t : times) {
        sqSum += (t - avg) * (t - avg);
    }
    double stdDev = std::sqrt(sqSum / times.size());
    
    BenchmarkResult result;
    result.name = name;
    result.avgTimeMs = avg;
    result.minTimeMs = minTime;
    result.maxTimeMs = maxTime;
    result.stdDevMs = stdDev;
    result.iterations = iterations;
    result.opsPerSecond = 1000.0 / avg;
    
    return result;
}

void printResult(const BenchmarkResult& r) {
    std::cout << std::left << std::setw(40) << r.name
              << std::right << std::fixed << std::setprecision(3)
              << std::setw(12) << r.avgTimeMs << " ms"
              << std::setw(12) << r.minTimeMs << " ms"
              << std::setw(12) << r.opsPerSecond << " ops/s";
    
    if (r.mbPerSecond > 0) {
        std::cout << std::setw(12) << r.mbPerSecond << " MB/s";
    }
    std::cout << "\n";
}

void printHeader() {
    std::cout << std::left << std::setw(40) << "Benchmark"
              << std::right << std::setw(15) << "Avg"
              << std::setw(15) << "Min"
              << std::setw(15) << "Ops/sec"
              << "\n";
    std::cout << std::string(85, '-') << "\n";
}

// ============================================================================
// XML Document Generators
// ============================================================================

std::string generateSimpleXml(size_t elements) {
    std::ostringstream oss;
    oss << "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n";
    oss << "<root>\n";
    for (size_t i = 0; i < elements; ++i) {
        oss << "  <item id=\"" << i << "\">Content " << i << "</item>\n";
    }
    oss << "</root>";
    return oss.str();
}

std::string generateNestedXml(size_t depth, size_t width) {
    std::ostringstream oss;
    oss << "<?xml version=\"1.0\"?>\n";
    
    std::function<void(size_t, size_t)> generate = [&](size_t d, size_t indent) {
        std::string ind(indent * 2, ' ');
        if (d == 0) {
            for (size_t i = 0; i < width; ++i) {
                oss << ind << "<leaf id=\"" << i << "\">Data</leaf>\n";
            }
        } else {
            for (size_t i = 0; i < width; ++i) {
                oss << ind << "<level" << d << " idx=\"" << i << "\">\n";
                generate(d - 1, indent + 1);
                oss << ind << "</level" << d << ">\n";
            }
        }
    };
    
    oss << "<root>\n";
    generate(depth, 1);
    oss << "</root>";
    return oss.str();
}

std::string generateAttributeHeavyXml(size_t elements, size_t attrsPerElement) {
    std::ostringstream oss;
    oss << "<?xml version=\"1.0\"?>\n<root>\n";
    
    for (size_t i = 0; i < elements; ++i) {
        oss << "  <item";
        for (size_t j = 0; j < attrsPerElement; ++j) {
            oss << " attr" << j << "=\"value" << j << "_" << i << "\"";
        }
        oss << "/>\n";
    }
    
    oss << "</root>";
    return oss.str();
}

std::string generateTextHeavyXml(size_t elements, size_t textSize) {
    std::ostringstream oss;
    std::string text(textSize, 'X');
    
    oss << "<?xml version=\"1.0\"?>\n<root>\n";
    for (size_t i = 0; i < elements; ++i) {
        oss << "  <content>" << text << "</content>\n";
    }
    oss << "</root>";
    return oss.str();
}

// ============================================================================
// Parsing Benchmarks
// ============================================================================

void runParsingBenchmarks() {
    std::cout << "\n+-------------------------------------------------------------------------------+\n";
    std::cout << "|                           PARSING BENCHMARKS                                  |\n";
    std::cout << "+-------------------------------------------------------------------------------+\n\n";
    
    printHeader();
    
    // Small document (10 elements)
    {
        std::string xml = generateSimpleXml(10);
        auto result = runBenchmark("Parse: 10 elements", [&]() {
            auto doc = XmlDocument::parse(xml);
            (void)doc;
        }, 1000);
        result.dataSize = xml.size();
        result.mbPerSecond = (xml.size() * result.opsPerSecond) / (1024.0 * 1024.0);
        printResult(result);
    }
    
    // Medium document (100 elements)
    {
        std::string xml = generateSimpleXml(100);
        auto result = runBenchmark("Parse: 100 elements", [&]() {
            auto doc = XmlDocument::parse(xml);
            (void)doc;
        }, 500);
        result.dataSize = xml.size();
        result.mbPerSecond = (xml.size() * result.opsPerSecond) / (1024.0 * 1024.0);
        printResult(result);
    }
    
    // Large document (1000 elements)
    {
        std::string xml = generateSimpleXml(1000);
        auto result = runBenchmark("Parse: 1000 elements", [&]() {
            auto doc = XmlDocument::parse(xml);
            (void)doc;
        }, 100);
        result.dataSize = xml.size();
        result.mbPerSecond = (xml.size() * result.opsPerSecond) / (1024.0 * 1024.0);
        printResult(result);
    }
    
    // Very large document (5000 elements)
    {
        std::string xml = generateSimpleXml(5000);
        auto result = runBenchmark("Parse: 5000 elements", [&]() {
            auto doc = XmlDocument::parse(xml);
            (void)doc;
        }, 50);
        result.dataSize = xml.size();
        result.mbPerSecond = (xml.size() * result.opsPerSecond) / (1024.0 * 1024.0);
        printResult(result);
    }
    
    // Nested document (depth 5, width 3)
    {
        std::string xml = generateNestedXml(5, 3);
        auto result = runBenchmark("Parse: Nested (d=5, w=3)", [&]() {
            auto doc = XmlDocument::parse(xml);
            (void)doc;
        }, 200);
        printResult(result);
    }
    
    // Attribute-heavy document
    {
        std::string xml = generateAttributeHeavyXml(100, 10);
        auto result = runBenchmark("Parse: 100 elements, 10 attrs each", [&]() {
            auto doc = XmlDocument::parse(xml);
            (void)doc;
        }, 200);
        printResult(result);
    }
    
    // Text-heavy document
    {
        std::string xml = generateTextHeavyXml(50, 1000);
        auto result = runBenchmark("Parse: 50 elements, 1KB text each", [&]() {
            auto doc = XmlDocument::parse(xml);
            (void)doc;
        }, 100);
        result.dataSize = xml.size();
        result.mbPerSecond = (xml.size() * result.opsPerSecond) / (1024.0 * 1024.0);
        printResult(result);
    }
}

// ============================================================================
// Serialization Benchmarks
// ============================================================================

void runSerializationBenchmarks() {
    std::cout << "\n+-------------------------------------------------------------------------------+\n";
    std::cout << "|                         SERIALIZATION BENCHMARKS                              |\n";
    std::cout << "+-------------------------------------------------------------------------------+\n\n";
    
    printHeader();
    
    // Build test documents
    auto smallDoc = XmlDocument::parse(generateSimpleXml(10));
    auto mediumDoc = XmlDocument::parse(generateSimpleXml(100));
    auto largeDoc = XmlDocument::parse(generateSimpleXml(1000));
    
    // Small document serialization
    {
        auto result = runBenchmark("Serialize: 10 elements (pretty)", [&]() {
            std::string xml = smallDoc->toXmlString(true);
            (void)xml;
        }, 1000);
        printResult(result);
    }
    
    // Small document minified
    {
        auto result = runBenchmark("Serialize: 10 elements (minified)", [&]() {
            std::string xml = smallDoc->toMinifiedXml();
            (void)xml;
        }, 1000);
        printResult(result);
    }
    
    // Medium document serialization
    {
        auto result = runBenchmark("Serialize: 100 elements (pretty)", [&]() {
            std::string xml = mediumDoc->toXmlString(true);
            (void)xml;
        }, 500);
        printResult(result);
    }
    
    // Large document serialization
    {
        auto result = runBenchmark("Serialize: 1000 elements (pretty)", [&]() {
            std::string xml = largeDoc->toXmlString(true);
            (void)xml;
        }, 100);
        printResult(result);
    }
    
    // Large document minified
    {
        auto result = runBenchmark("Serialize: 1000 elements (minified)", [&]() {
            std::string xml = largeDoc->toMinifiedXml();
            (void)xml;
        }, 100);
        printResult(result);
    }
}

// ============================================================================
// XPath Query Benchmarks
// ============================================================================

void runXPathBenchmarks() {
    std::cout << "\n+-------------------------------------------------------------------------------+\n";
    std::cout << "|                           XPATH QUERY BENCHMARKS                              |\n";
    std::cout << "+-------------------------------------------------------------------------------+\n\n";
    
    printHeader();
    
    // Build test document
    auto doc = XmlDocument::parse(generateSimpleXml(1000));
    
    // Simple path query
    {
        auto result = runBenchmark("XPath: /root/item (1000 elements)", [&]() {
            auto results = doc->query("/root/item");
            (void)results;
        }, 500);
        printResult(result);
    }
    
    // Attribute predicate query
    {
        auto result = runBenchmark("XPath: //item[@id='500']", [&]() {
            auto results = doc->query("//item[@id='500']");
            (void)results;
        }, 500);
        printResult(result);
    }
    
    // Descendant query
    {
        auto result = runBenchmark("XPath: //item (descendant)", [&]() {
            auto results = doc->query("//item");
            (void)results;
        }, 500);
        printResult(result);
    }
    
    // Position predicate
    {
        auto result = runBenchmark("XPath: /root/item[1]", [&]() {
            auto results = doc->query("/root/item[1]");
            (void)results;
        }, 1000);
        printResult(result);
    }
    
    // Nested document XPath
    auto nestedDoc = XmlDocument::parse(generateNestedXml(4, 4));
    
    {
        auto result = runBenchmark("XPath: //leaf (nested d=4,w=4)", [&]() {
            auto results = nestedDoc->query("//leaf");
            (void)results;
        }, 200);
        printResult(result);
    }
}

// ============================================================================
// Builder Pattern Benchmarks
// ============================================================================

void runBuilderBenchmarks() {
    std::cout << "\n+-------------------------------------------------------------------------------+\n";
    std::cout << "|                         BUILDER PATTERN BENCHMARKS                            |\n";
    std::cout << "+-------------------------------------------------------------------------------+\n\n";
    
    printHeader();
    
    // Build 10 elements
    {
        auto result = runBenchmark("Builder: 10 elements", [&]() {
            XmlBuilder builder("root");
            for (int i = 0; i < 10; ++i) {
                builder.begin("item")
                       .attr("id", std::to_string(i))
                       .text("Content")
                       .end();
            }
            auto root = builder.build();
            (void)root;
        }, 1000);
        printResult(result);
    }
    
    // Build 100 elements
    {
        auto result = runBenchmark("Builder: 100 elements", [&]() {
            XmlBuilder builder("root");
            for (int i = 0; i < 100; ++i) {
                builder.begin("item")
                       .attr("id", std::to_string(i))
                       .text("Content")
                       .end();
            }
            auto root = builder.build();
            (void)root;
        }, 500);
        printResult(result);
    }
    
    // Build 1000 elements
    {
        auto result = runBenchmark("Builder: 1000 elements", [&]() {
            XmlBuilder builder("root");
            for (int i = 0; i < 1000; ++i) {
                builder.begin("item")
                       .attr("id", std::to_string(i))
                       .text("Content")
                       .end();
            }
            auto root = builder.build();
            (void)root;
        }, 100);
        printResult(result);
    }
    
    // Build nested structure
    {
        auto result = runBenchmark("Builder: Nested (depth 10)", [&]() {
            XmlBuilder builder("root");
            for (int i = 0; i < 10; ++i) {
                builder.begin("level" + std::to_string(i));
            }
            builder.text("deep content");
            for (int i = 0; i < 10; ++i) {
                builder.end();
            }
            auto root = builder.build();
            (void)root;
        }, 1000);
        printResult(result);
    }
}

// ============================================================================
// Crypto Benchmarks
// ============================================================================

void runCryptoBenchmarks() {
    std::cout << "\n+-------------------------------------------------------------------------------+\n";
    std::cout << "|                            CRYPTO BENCHMARKS                                  |\n";
    std::cout << "+-------------------------------------------------------------------------------+\n\n";
    
    printHeader();
    
    // Generate test data
    std::string smallData(100, 'A');
    std::string mediumData(1000, 'B');
    std::string largeData(10000, 'C');
    
    // Base64 encode small
    {
        auto result = runBenchmark("Base64 encode: 100 bytes", [&]() {
            auto encoded = encoding::Base64::encode(smallData);
            (void)encoded;
        }, 10000);
        printResult(result);
    }
    
    // Base64 encode medium
    {
        auto result = runBenchmark("Base64 encode: 1KB", [&]() {
            auto encoded = encoding::Base64::encode(mediumData);
            (void)encoded;
        }, 5000);
        printResult(result);
    }
    
    // Base64 encode large
    {
        auto result = runBenchmark("Base64 encode: 10KB", [&]() {
            auto encoded = encoding::Base64::encode(largeData);
            (void)encoded;
        }, 1000);
        printResult(result);
    }
    
    // Base64 decode
    std::string encoded = encoding::Base64::encode(largeData);
    {
        auto result = runBenchmark("Base64 decode: 10KB", [&]() {
            auto decoded = encoding::Base64::decode(encoded);
            (void)decoded;
        }, 1000);
        printResult(result);
    }
    
    // XOR cipher
    std::string key = "secretkey123";
    {
        auto result = runBenchmark("XOR cipher: 10KB", [&]() {
            auto encrypted = crypto::XorCipher::encrypt(largeData, key);
            (void)encrypted;
        }, 1000);
        printResult(result);
    }
    
    // Hash
    {
        auto result = runBenchmark("Hash (DJB2): 10KB", [&]() {
            auto hash = crypto::SimpleHash::hash(largeData);
            (void)hash;
        }, 5000);
        printResult(result);
    }
    
    // Document signing
    auto doc = XmlDocument::parse(generateSimpleXml(100));
    {
        auto result = runBenchmark("Document sign: 100 elements", [&]() {
            auto sig = DocumentSigner::sign(*doc);
            (void)sig;
        }, 500);
        printResult(result);
    }
}

// ============================================================================
// Binary XML Benchmarks
// ============================================================================

void runBinaryXmlBenchmarks() {
    std::cout << "\n+-------------------------------------------------------------------------------+\n";
    std::cout << "|                          BINARY XML BENCHMARKS                                |\n";
    std::cout << "+-------------------------------------------------------------------------------+\n\n";
    
    printHeader();
    
    // Build test documents
    auto smallDoc = XmlDocument::parse(generateSimpleXml(10));
    auto mediumDoc = XmlDocument::parse(generateSimpleXml(100));
    auto largeDoc = XmlDocument::parse(generateSimpleXml(1000));
    
    // Serialize small
    {
        binary::BinaryXmlWriter writer;
        auto result = runBenchmark("Binary serialize: 10 elements", [&]() {
            auto data = writer.serialize(*smallDoc);
            (void)data;
        }, 1000);
        printResult(result);
    }
    
    // Serialize medium
    {
        binary::BinaryXmlWriter writer;
        auto result = runBenchmark("Binary serialize: 100 elements", [&]() {
            auto data = writer.serialize(*mediumDoc);
            (void)data;
        }, 500);
        printResult(result);
    }
    
    // Serialize large
    {
        binary::BinaryXmlWriter writer;
        auto result = runBenchmark("Binary serialize: 1000 elements", [&]() {
            auto data = writer.serialize(*largeDoc);
            (void)data;
        }, 100);
        printResult(result);
    }
    
    // Deserialize
    binary::BinaryXmlWriter writer;
    auto binaryData = writer.serialize(*largeDoc);
    
    {
        binary::BinaryXmlReader reader;
        auto result = runBenchmark("Binary deserialize: 1000 elements", [&]() {
            auto doc = reader.deserialize(binaryData);
            (void)doc;
        }, 100);
        printResult(result);
    }
    
    // Compare binary vs text size
    std::cout << "\nSize Comparison:\n";
    std::cout << "  Text XML (1000 elements):   " << largeDoc->serialize().size() << " bytes\n";
    std::cout << "  Binary XML (1000 elements): " << binaryData.size() << " bytes\n";
    std::cout << "  Compression ratio:          " 
              << std::fixed << std::setprecision(2) 
              << (100.0 * binaryData.size() / largeDoc->serialize().size()) << "%\n";
}

// ============================================================================
// Memory and Throughput Benchmarks
// ============================================================================

void runThroughputBenchmarks() {
    std::cout << "\n+-------------------------------------------------------------------------------+\n";
    std::cout << "|                         THROUGHPUT BENCHMARKS                                 |\n";
    std::cout << "+-------------------------------------------------------------------------------+\n\n";
    
    // Parse throughput test
    std::cout << "Parse Throughput (1 second sustained):\n";
    std::cout << std::string(50, '-') << "\n";
    
    std::string xml = generateSimpleXml(100);
    size_t parseCount = 0;
    auto start = std::chrono::steady_clock::now();
    
    while (std::chrono::steady_clock::now() - start < std::chrono::seconds(1)) {
        auto doc = XmlDocument::parse(xml);
        (void)doc;
        parseCount++;
    }
    
    double mbParsed = (parseCount * xml.size()) / (1024.0 * 1024.0);
    std::cout << "  Documents parsed: " << parseCount << "\n";
    std::cout << "  Data throughput:  " << std::fixed << std::setprecision(2) 
              << mbParsed << " MB/s\n\n";
    
    // Serialize throughput test
    std::cout << "Serialize Throughput (1 second sustained):\n";
    std::cout << std::string(50, '-') << "\n";
    
    auto doc = XmlDocument::parse(xml);
    size_t serializeCount = 0;
    size_t totalBytes = 0;
    start = std::chrono::steady_clock::now();
    
    while (std::chrono::steady_clock::now() - start < std::chrono::seconds(1)) {
        std::string output = doc->serialize();
        totalBytes += output.size();
        serializeCount++;
    }
    
    double mbSerialized = totalBytes / (1024.0 * 1024.0);
    std::cout << "  Documents serialized: " << serializeCount << "\n";
    std::cout << "  Data throughput:      " << std::fixed << std::setprecision(2) 
              << mbSerialized << " MB/s\n";
}

// ============================================================================
// Main Benchmark Runner
// ============================================================================

int main() {
    std::cout << "\n";
    std::cout << "+-------------------------------------------------------------------------------+\n";
    std::cout << "|             W3C Object Oriented XML Framework v4.2.8 - Performance Benchmark Suite               |\n";
    std::cout << "|                              " << version::DATE << "                                   |\n";
    std::cout << "+-------------------------------------------------------------------------------+\n";
    
    std::cout << "\nSystem Information:\n";
    std::cout << "  XML Framework Version: " << version::STRING << "\n";
    #if defined(XML_PLATFORM_WINDOWS)
        std::cout << "  Platform: Windows\n";
    #elif defined(XML_PLATFORM_MACOS)
        std::cout << "  Platform: macOS\n";
    #elif defined(XML_PLATFORM_LINUX)
        std::cout << "  Platform: Linux\n";
    #endif
    std::cout << "  Compiler: ";
    #if defined(__clang__)
        std::cout << "Clang " << __clang_major__ << "." << __clang_minor__ << "\n";
    #elif defined(__GNUC__)
        std::cout << "GCC " << __GNUC__ << "." << __GNUC_MINOR__ << "\n";
    #elif defined(_MSC_VER)
        std::cout << "MSVC " << _MSC_VER << "\n";
    #else
        std::cout << "Unknown\n";
    #endif
    
    auto totalStart = std::chrono::steady_clock::now();
    
    runParsingBenchmarks();
    runSerializationBenchmarks();
    runXPathBenchmarks();
    runBuilderBenchmarks();
    runCryptoBenchmarks();
    runBinaryXmlBenchmarks();
    runThroughputBenchmarks();
    
    auto totalEnd = std::chrono::steady_clock::now();
    auto totalDuration = std::chrono::duration_cast<std::chrono::seconds>(totalEnd - totalStart);
    
    std::cout << "\n+-------------------------------------------------------------------------------+\n";
    std::cout << "|                           BENCHMARK COMPLETE                                  |\n";
    std::cout << "+-------------------------------------------------------------------------------+\n";
    std::cout << "|  Total benchmark time: " << std::setw(3) << totalDuration.count() << " seconds                                        |\n";
    std::cout << "+-------------------------------------------------------------------------------+\n\n";
    
    return 0;
}
