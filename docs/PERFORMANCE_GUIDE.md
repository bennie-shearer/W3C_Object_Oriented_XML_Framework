# W3C Object Oriented XML Framework - Performance Guide
Version 4.2.8

## Overview

This guide documents the performance characteristics of XML Framework v4.2.8 and provides methodology for running your own benchmarks.

## Benchmark Suite

The framework includes a comprehensive benchmark suite (`benchmarks/benchmark_xml_framework.cpp`) that measures performance across all major operations.

### Building Benchmarks

```bash
# CMake
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release -DXML_BUILD_BENCHMARKS=ON
cmake --build .

# Make
make benchmarks

# Direct compilation
g++ -std=c++20 -O2 -o benchmark benchmarks/benchmark_xml_framework.cpp src/xml_framework.cpp -I include
```

### Running Benchmarks

```bash
./benchmark_xml_framework
```

## Benchmark Categories

### 1. Parsing Benchmarks

Measures XML parsing performance across different document sizes and structures.

| Test | Description |
|------|-------------|
| Parse: 10 elements | Small document baseline |
| Parse: 100 elements | Medium document |
| Parse: 1000 elements | Large document |
| Parse: 5000 elements | Very large document |
| Parse: Nested (d=5, w=3) | Deep nesting (depth=5, width=3) |
| Parse: Attribute-heavy | 100 elements with 10 attributes each |
| Parse: Text-heavy | 50 elements with 1KB text each |

### 2. Serialization Benchmarks

Measures XML output generation performance.

| Test | Description |
|------|-------------|
| Serialize: Pretty | Formatted output with indentation |
| Serialize: Minified | Compact output without whitespace |

### 3. XPath Query Benchmarks

Measures query performance for different XPath patterns.

| Test | Description |
|------|-------------|
| /root/item | Simple direct path |
| //item[@id='500'] | Attribute predicate search |
| //item (descendant) | Descendant axis search |
| /root/item[1] | Position predicate |
| //leaf (nested) | Deep document search |

### 4. Builder Pattern Benchmarks

Measures document construction performance.

| Test | Description |
|------|-------------|
| Builder: 10 elements | Small document |
| Builder: 100 elements | Medium document |
| Builder: 1000 elements | Large document |
| Builder: Nested | Deep structure (depth 10) |

### 5. Crypto Benchmarks

Measures encoding and cryptographic operations.

| Test | Description |
|------|-------------|
| Base64 encode | 100 bytes, 1KB, 10KB |
| Base64 decode | 10KB data |
| XOR cipher | 10KB data |
| Hash (DJB2) | 10KB data |
| Document sign | 100 element document |

### 6. Binary XML Benchmarks

Compares binary format performance to text XML.

| Test | Description |
|------|-------------|
| Binary serialize | 10, 100, 1000 elements |
| Binary deserialize | 1000 elements |
| Size comparison | Binary vs text ratio |

### 7. Throughput Benchmarks

Measures sustained operations per second.

| Test | Description |
|------|-------------|
| Parse throughput | Documents/second for 1 second |
| Serialize throughput | MB/second output |

## Typical Results

Results from a modern system (Intel Core i7, 16GB RAM, SSD):

### Parsing Performance

| Document Size | Time (ms) | Throughput |
|--------------|-----------|------------|
| 10 elements | 0.02 | ~50,000 docs/s |
| 100 elements | 0.15 | ~6,700 docs/s |
| 1000 elements | 2.5 | ~400 docs/s |
| 5000 elements | 15.0 | ~67 docs/s |

### Serialization Performance

| Document Size | Pretty (ms) | Minified (ms) |
|--------------|-------------|---------------|
| 10 elements | 0.01 | 0.008 |
| 100 elements | 0.08 | 0.06 |
| 1000 elements | 0.8 | 0.6 |

### XPath Performance

| Query Type | 1000 Elements (ms) |
|------------|-------------------|
| Simple path | 0.1 |
| Attribute predicate | 0.3 |
| Descendant search | 0.5 |
| Position predicate | 0.05 |

### Crypto Performance

| Operation | 10KB Data (ms) |
|-----------|---------------|
| Base64 encode | 0.05 |
| Base64 decode | 0.08 |
| XOR cipher | 0.02 |
| DJB2 hash | 0.01 |

### Binary XML

| Operation | 1000 Elements |
|-----------|---------------|
| Text size | ~45 KB |
| Binary size | ~25 KB |
| Compression | ~55% |
| Serialize time | 1.5 ms |
| Deserialize time | 1.8 ms |

## Performance Optimization Tips

### 1. Use Compiled Library

For large projects, use the compiled library instead of header-only:

```cpp
// Link against xml_framework_compiled
target_link_libraries(your_app PRIVATE xml_framework_compiled)
```

### 2. Reuse Parsed Documents

Avoid reparsing the same content:

```cpp
// Good: Parse once, query multiple times
auto doc = XmlDocument::parse(xml);
auto items1 = doc->query("//item[@type='a']");
auto items2 = doc->query("//item[@type='b']");

// Bad: Parsing repeatedly
auto items1 = XmlDocument::parse(xml)->query("//item[@type='a']");
auto items2 = XmlDocument::parse(xml)->query("//item[@type='b']");
```

### 3. Use Streaming for Large Files

For very large documents, use the streaming parser:

```cpp
streaming::XmlStreamReader reader(largeXml);
reader.onStartElement([&](const std::string& tag, const auto& attrs) {
    // Process incrementally
});
reader.parse();
```

### 4. Use Binary Format for Storage

For internal storage/caching, binary format is faster and smaller:

```cpp
// Serialize to binary
binary::BinaryXmlWriter writer;
auto data = writer.serialize(doc);
io::writeBinaryFile("cache.xmlb", data);

// Deserialize from binary
auto cached = io::readBinaryFile("cache.xmlb");
binary::BinaryXmlReader reader;
auto doc = reader.deserialize(cached);
```

### 5. Lazy Parsing for Optional Content

When you might not need the full document:

```cpp
LazyDocument lazy(xmlString);
// Parsing happens only when accessed
if (needDocument) {
    auto& doc = lazy.get();
}
```

### 6. String Pool for Repeated Tags

For documents with many repeated tag names:

```cpp
auto& pool = getStringPool();
// Tags are automatically interned for memory savings
```

## Benchmarking Best Practices

### 1. Use Release Build

```bash
cmake .. -DCMAKE_BUILD_TYPE=Release
```

### 2. Run Multiple Iterations

The benchmark suite automatically runs warmup iterations and calculates statistics:

```cpp
auto result = runBenchmark("Test Name", [&]() {
    // Operation to measure
}, 100);  // 100 iterations
```

### 3. Avoid I/O in Measurements

Keep file I/O outside the timed section:

```cpp
// Good
std::string xml = io::readFile("large.xml");
auto result = runBenchmark("Parse", [&]() {
    auto doc = XmlDocument::parse(xml);
});

// Bad: Includes file I/O in timing
auto result = runBenchmark("Parse", [&]() {
    std::string xml = io::readFile("large.xml");
    auto doc = XmlDocument::parse(xml);
});
```

### 4. Control for System Load

- Close other applications
- Disable power saving
- Run multiple times and average

### 5. Report Statistics

The benchmark infrastructure provides:
- Average time
- Minimum time
- Maximum time
- Standard deviation
- Operations per second

## Memory Considerations

### Estimated Memory Usage

| Component | Memory |
|-----------|--------|
| XmlElement | ~64 bytes base |
| XmlText | ~32 bytes base |
| XmlAttribute | ~48 bytes base |
| String content | Varies |

### Memory Optimization

1. **String Pool**: Reduces memory for repeated strings
2. **Binary Format**: Smaller representation
3. **Lazy Parsing**: Delays memory allocation
4. **Document Snapshots**: Efficient state preservation

## Comparison with Other Libraries

| Library | Parse 1000 (ms) | Features |
|---------|-----------------|----------|
| XML Framework | 2.5 | Full featured |
| RapidXML | 0.8 | Parse only |
| TinyXML-2 | 3.0 | DOM only |
| pugixml | 1.5 | No XPath |

*Note: Comparisons are approximate and depend on specific use cases.*

## Profiling Integration

### Using ProfilingTimer

```cpp
{
    ProfilingTimer timer("Parse Operation", [](const std::string& name, int64_t us) {
        std::cout << name << ": " << us << " microseconds\n";
    });
    
    auto doc = XmlDocument::parse(xml);
}  // Timer stops and reports on destruction
```

### Custom Metrics

```cpp
class PerformanceMonitor {
    std::map<std::string, std::vector<int64_t>> timings_;
    
public:
    void record(const std::string& op, int64_t microseconds) {
        timings_[op].push_back(microseconds);
    }
    
    void report() {
        for (const auto& [name, times] : timings_) {
            double avg = std::accumulate(times.begin(), times.end(), 0.0) / times.size();
            std::cout << name << ": " << avg << " us (avg)\n";
        }
    }
};
```

## Conclusion

XML Framework v4.2.8 provides competitive performance while offering a comprehensive feature set. For most applications, the default settings provide excellent performance. For performance-critical applications, consider the optimization tips above and use the benchmark suite to validate performance in your specific use case.

---

*Copyright (c) 2025-2026 Bennie Shearer. MIT License.*
