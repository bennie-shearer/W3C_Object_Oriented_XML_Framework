/**
 * @file example_v400_features.cpp
 * @brief Demonstration of XML Framework v4.2.8 New Features
 * @author Bennie Shearer (retired)
 * @version 4.2.8
 * @date 2026-01-09
 */

#include "../include/xml_framework.hpp"
#include <iostream>
#include <sstream>

using namespace xml;

int main() {
    std::cout << "===========================================\n";
    std::cout << version::getFullVersion() << "\n";
    std::cout << "===========================================\n\n";
    
    // =========================================================================
    // 1. Base64 Encoding/Decoding
    // =========================================================================
    std::cout << "1. Base64 Encoding/Decoding\n";
    
    std::string original = "Hello, XML Framework v4.2.8!";
    std::string encoded = encoding::Base64::encode(original);
    std::string decoded = encoding::Base64::decode(encoded);
    
    std::cout << "   Original: " << original << "\n";
    std::cout << "   Encoded:  " << encoded << "\n";
    std::cout << "   Decoded:  " << decoded << "\n\n";
    
    // =========================================================================
    // 2. XOR Cipher Encryption
    // =========================================================================
    std::cout << "2. XOR Cipher Encryption\n";
    
    std::string plaintext = "Secret XML data";
    std::string key = "MySecretKey";
    std::string encryptedB64 = crypto::XorCipher::encryptBase64(plaintext, key);
    std::string decrypted = crypto::XorCipher::decryptBase64(encryptedB64, key);
    
    std::cout << "   Plaintext:  " << plaintext << "\n";
    std::cout << "   Encrypted:  " << encryptedB64 << "\n";
    std::cout << "   Decrypted:  " << decrypted << "\n\n";
    
    // =========================================================================
    // 3. Document Hashing
    // =========================================================================
    std::cout << "3. Document Hashing\n";
    
    std::string testStr = "XML Framework Test";
    std::cout << "   String: \"" << testStr << "\"\n";
    std::cout << "   Hash:   " << crypto::SimpleHash::hashHex(testStr) << "\n\n";
    
    // =========================================================================
    // 4. Document Signing
    // =========================================================================
    std::cout << "4. Document Signing\n";
    
    XmlDocument doc;
    doc.setRoot(std::make_shared<XmlElement>("document"));
    doc.root()->setAttribute("id", "test-001");
    doc.root()->addText("Important content");
    
    auto signature = DocumentSigner::sign(doc);
    std::cout << "   Document hash: " << signature.documentHash << "\n";
    std::cout << "   Timestamp:     " << signature.timestamp << "\n";
    std::cout << "   Verified:      " << (DocumentSigner::verify(doc, signature) ? "Yes" : "No") << "\n\n";
    
    // =========================================================================
    // 5. Element Path Tracking
    // =========================================================================
    std::cout << "5. Element Path Tracking (XPath-style)\n";
    
    auto docResult = XmlDocument::parse(
        "<root><items><item id='1'>A</item><item id='2'>B</item></items></root>");
    
    if (docResult) {
        auto items = docResult->root()->findAll("items");
        if (!items.empty()) {
            auto itemList = items[0]->findAll("item");
            for (const auto& item : itemList) {
                std::cout << "   Path: " << PathTracker::getPath(item) << "\n";
            }
        }
    }
    std::cout << "\n";
    
    // =========================================================================
    // 6. Lazy Document Parsing
    // =========================================================================
    std::cout << "6. Lazy Document Parsing\n";
    
    LazyDocument lazyDoc("<root><data>Lazily parsed content</data></root>");
    std::cout << "   Source size: " << lazyDoc.sourceSize() << " bytes\n";
    std::cout << "   Is parsed:   " << (lazyDoc.isParsed() ? "Yes" : "No") << "\n";
    
    // Access triggers parsing
    auto& parsedDoc = lazyDoc.get();
    std::cout << "   After access: " << (lazyDoc.isParsed() ? "Yes" : "No") << "\n";
    std::cout << "   Root tag:    " << parsedDoc.root()->tag() << "\n\n";
    
    // =========================================================================
    // 7. XML Catalog
    // =========================================================================
    std::cout << "7. XML Catalog for URI Resolution\n";
    
    XmlCatalog catalog;
    catalog.addPublicId("-//W3C//DTD HTML 4.01//EN", "file:///dtd/html4.dtd");
    catalog.addSystemId("http://www.w3.org/TR/xhtml1/DTD/xhtml1-strict.dtd", 
                        "file:///dtd/xhtml1-strict.dtd");
    catalog.addUriMapping("http://example.com/schema", "file:///schemas/example.xsd");
    
    auto resolved = catalog.resolvePublic("-//W3C//DTD HTML 4.01//EN");
    std::cout << "   Public ID resolved: " << (resolved ? *resolved : "not found") << "\n\n";
    
    // =========================================================================
    // 8. Batch Processing
    // =========================================================================
    std::cout << "8. Batch Document Processing\n";
    
    std::vector<std::pair<std::string, std::string>> documents = {
        {"doc1.xml", "<root><item>1</item></root>"},
        {"doc2.xml", "<root><item>2</item></root>"},
        {"doc3.xml", "<invalid>"},  // Will fail
        {"doc4.xml", "<root><item>4</item></root>"}
    };
    
    int processedCount = 0;
    auto batchResult = BatchProcessor::processStrings(
        documents,
        [&](XmlDocument& d, const std::string& name) {
            processedCount++;
        }
    );
    
    std::cout << "   Total: " << batchResult.totalFiles << "\n";
    std::cout << "   Success: " << batchResult.successCount << "\n";
    std::cout << "   Errors: " << batchResult.errorCount << "\n";
    std::cout << "   Duration: " << batchResult.duration.count() << " ms\n\n";
    
    // =========================================================================
    // 9. Custom Validation Callbacks
    // =========================================================================
    std::cout << "9. Custom Validation Callbacks\n";
    
    ValidationCallbacks validator;
    
    // Add validator that requires 'id' attribute on 'item' elements
    validator.addElementValidator("item", [](const std::shared_ptr<XmlElement>& elem, std::string& error) {
        if (!elem->hasAttribute("id")) {
            error = "Missing required 'id' attribute";
            return false;
        }
        return true;
    });
    
    auto validDocResult = XmlDocument::parse("<root><item id='1'>OK</item><item>Missing ID</item></root>");
    if (validDocResult) {
        auto errors = validator.validate(*validDocResult);
        std::cout << "   Validation errors: " << errors.size() << "\n";
        for (const auto& e : errors) {
            std::cout << "   - " << e << "\n";
        }
    }
    std::cout << "\n";
    
    // =========================================================================
    // 10. Document Normalization
    // =========================================================================
    std::cout << "10. Document Normalization\n";
    
    auto normalizeResult = XmlDocument::parse("<root>  Multiple   spaces   </root>");
    if (normalizeResult) {
        std::cout << "   Before: \"" << normalizeResult->root()->getText() << "\"\n";
        
        NormalizerOptions opts;
        opts.whitespaceMode = WhitespaceMode::Collapse;
        DocumentNormalizer::normalize(*normalizeResult, opts);
        
        std::cout << "   After:  \"" << normalizeResult->root()->getText() << "\"\n";
    }
    std::cout << "\n";
    
    // =========================================================================
    // 11. Element Iterator
    // =========================================================================
    std::cout << "11. Range-Based Element Iteration\n";
    
    auto iterDocResult = XmlDocument::parse("<root><a><b/><c/></a><d><e/></d></root>");
    if (iterDocResult) {
        ElementIterator iter(iterDocResult->root(), true);
        std::cout << "   Elements found: " << iter.size() << "\n";
        std::cout << "   Tags: ";
        for (auto elem : iter) {
            std::cout << elem->tag() << " ";
        }
        std::cout << "\n\n";
    }
    
    // =========================================================================
    // 12. Enhanced Statistics
    // =========================================================================
    std::cout << "12. Enhanced Document Statistics\n";
    
    auto statsDocResult = XmlDocument::parse(
        "<root attr='value'>"
        "<a><b>text1</b><b>text2</b></a>"
        "<a><c attr='x'>text3</c></a>"
        "<!-- comment -->"
        "</root>");
    
    if (statsDocResult) {
        auto stats = EnhancedAnalyzer::analyze(*statsDocResult);
        std::cout << "   Elements: " << stats.elementCount << "\n";
        std::cout << "   Max Depth: " << stats.maxDepth << "\n";
        std::cout << "   Unique Tags: " << stats.uniqueTags << "\n";
        std::cout << "   Comments: " << stats.commentCount << "\n";
    }
    std::cout << "\n";
    
    // =========================================================================
    // 13. Profiling Timer
    // =========================================================================
    std::cout << "13. Profiling Timer\n";
    
    {
        ProfilingTimer timer("Parse operation", [](const std::string& name, int64_t us) {
            std::cout << "   " << name << " completed in " << us << " us\n";
        });
        
        for (int i = 0; i < 100; ++i) {
            auto r = XmlDocument::parse("<test><item>data</item></test>");
        }
    }
    std::cout << "\n";
    
    // =========================================================================
    // 14. Whitespace Modes
    // =========================================================================
    std::cout << "14. Whitespace Handling Modes\n";
    
    std::string wsText = "  Hello   World  ";
    
    NormalizerOptions preserveOpts;
    preserveOpts.whitespaceMode = WhitespaceMode::Preserve;
    
    NormalizerOptions collapseOpts;
    collapseOpts.whitespaceMode = WhitespaceMode::Collapse;
    
    NormalizerOptions stripOpts;
    stripOpts.whitespaceMode = WhitespaceMode::Strip;
    
    std::cout << "   Original: \"" << wsText << "\"\n";
    std::cout << "   (Modes: Preserve, Normalize, Collapse, Strip)\n\n";
    
    std::cout << "===========================================\n";
    std::cout << "All v4.2.8 features demonstrated successfully!\n";
    std::cout << "===========================================\n";
    
    return 0;
}
