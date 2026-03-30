#include "tlv_parser.hpp"

#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

static std::string toHex(const std::vector<uint8_t>& bytes) {
    std::ostringstream oss;
    for (uint8_t b : bytes) {
        oss << std::uppercase << std::hex << std::setw(2) << std::setfill('0')
            << static_cast<int>(b);
    }
    return oss.str();
}

static void printNodes(const std::vector<TLVNode>& nodes, int level = 0) {
    const std::string indent(level * 2, ' ');

    for (const auto& node : nodes) {
        std::cout << indent
                  << "Tag: " << node.tag
                  << " | Len: " << node.length
                  << " | Value: " << toHex(node.value)
                  << " | Desc: " << node.description
                  << "\n";

        if (!node.children.empty()) {
            printNodes(node.children, level + 1);
        }
    }
}

int main(int argc, char* argv[]) {
    try {
        if (argc < 2) {
            std::cerr << "Usage: " << argv[0] << " <HEX_TLV>\n";
            return 1;
        }

        const std::string input = argv[1];

        TLVParser parser;
        auto nodes = parser.parseHex(input);

        printNodes(nodes);
    } catch (const std::exception& ex) {
        std::cerr << "Error: " << ex.what() << '\n';
        return 1;
    }

    return 0;
}