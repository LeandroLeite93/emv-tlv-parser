#include "tlv_parser.hpp"

#include <cassert>
#include <iostream>
#include <string>
#include <vector>

static void testParseSimpleTlv() {
    TLVParser parser;

    const std::string input = "9F02060000000010005F2A02098682025800";
    auto nodes = parser.parseHex(input);

    assert(nodes.size() == 3);

    assert(nodes[0].tag == "9F02");
    assert(nodes[0].length == 6);
    assert(nodes[0].description == "Amount, Authorised");

    assert(nodes[1].tag == "5F2A");
    assert(nodes[1].length == 2);
    assert(nodes[1].description == "Transaction Currency Code");

    assert(nodes[2].tag == "82");
    assert(nodes[2].length == 2);
    assert(nodes[2].description == "Application Interchange Profile");
}

static void testRejectOddLengthHex() {
    TLVParser parser;

    bool thrown = false;
    try {
        parser.parseHex("9F020");
    } catch (const std::exception&) {
        thrown = true;
    }

    assert(thrown && "Expected exception for odd-length hex string");
}

static void testRejectInvalidHexCharacter() {
    TLVParser parser;

    bool thrown = false;
    try {
        parser.parseHex("9F02GG");
    } catch (const std::exception&) {
        thrown = true;
    }

    assert(thrown && "Expected exception for invalid hex character");
}

static void testRejectInvalidLengthOverflow() {
    TLVParser parser;

    bool thrown = false;
    try {
        parser.parseHex("9F02060000");
    } catch (const std::exception&) {
        thrown = true;
    }

    assert(thrown && "Expected exception when TLV length exceeds buffer");
}

static void testUnknownTagDescription() {
    TLVParser parser;

    const std::string input = "9F7C020001";
    auto nodes = parser.parseHex(input);

    assert(nodes.size() == 1);
    assert(nodes[0].tag == "9F7C");
    assert(nodes[0].length == 2);
    assert(nodes[0].description == "Unknown tag");
}

int main() {
    testParseSimpleTlv();
    testRejectOddLengthHex();
    testRejectInvalidHexCharacter();
    testRejectInvalidLengthOverflow();
    testUnknownTagDescription();

    std::cout << "[OK] All parser tests passed.\n";
    return 0;
}