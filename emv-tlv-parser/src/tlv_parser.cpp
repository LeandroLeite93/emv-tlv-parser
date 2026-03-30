#include "tlv_parser.hpp"
#include "emv_tags.hpp"

#include <cctype>
#include <iomanip>
#include <sstream>
#include <stdexcept>

std::vector<TLVNode> TLVParser::parseHex(const std::string& hex) {
    auto buffer = hexToBytes(hex);
    std::size_t offset = 0;
    return parseBuffer(buffer, offset, buffer.size());
}

std::vector<uint8_t> TLVParser::hexToBytes(const std::string& hex) {
    if (hex.empty()) {
        throw std::runtime_error("Input hex string is empty");
    }

    if (hex.size() % 2 != 0) {
        throw std::runtime_error("Hex string must have even length");
    }

    for (char c : hex) {
        if (!std::isxdigit(static_cast<unsigned char>(c))) {
            throw std::runtime_error("Hex string contains invalid character");
        }
    }

    std::vector<uint8_t> bytes;
    bytes.reserve(hex.size() / 2);

    for (std::size_t i = 0; i < hex.size(); i += 2) {
        std::string byteStr = hex.substr(i, 2);
        bytes.push_back(static_cast<uint8_t>(std::stoul(byteStr, nullptr, 16)));
    }

    return bytes;
}

std::vector<TLVNode> TLVParser::parseBuffer(const std::vector<uint8_t>& buffer, std::size_t& offset, std::size_t end) {
    std::vector<TLVNode> nodes;

    while (offset < end) {
        TLVNode node;

        node.tag = parseTag(buffer, offset);
        node.length = parseLength(buffer, offset);
        node.description = getEmvTagDescription(node.tag);

        if (offset + node.length > end) {
            throw std::runtime_error("TLV length exceeds available buffer");
        }

        node.value.assign(buffer.begin() + static_cast<long>(offset),
                          buffer.begin() + static_cast<long>(offset + node.length));

        if (isConstructedTag(node.tag)) {
            std::size_t childOffset = 0;
            node.children = parseBuffer(node.value, childOffset, node.value.size());
            if (childOffset != node.value.size()) {
                throw std::runtime_error("Constructed TLV parsing did not consume full value");
            }
        }

        offset += node.length;
        nodes.push_back(std::move(node));
    }

    return nodes;
}

std::string TLVParser::parseTag(const std::vector<uint8_t>& buffer, std::size_t& offset) {
    if (offset >= buffer.size()) {
        throw std::runtime_error("Unexpected end of buffer while reading tag");
    }

    std::ostringstream oss;
    uint8_t first = buffer[offset++];
    oss << std::uppercase << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(first);

    if ((first & 0x1F) == 0x1F) {
        while (offset < buffer.size()) {
            uint8_t next = buffer[offset++];
            oss << std::uppercase << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(next);

            if ((next & 0x80) == 0) {
                break;
            }
        }
    }

    return oss.str();
}

std::size_t TLVParser::parseLength(const std::vector<uint8_t>& buffer, std::size_t& offset) {
    if (offset >= buffer.size()) {
        throw std::runtime_error("Unexpected end of buffer while reading length");
    }

    uint8_t first = buffer[offset++];

    if ((first & 0x80) == 0) {
        return first;
    }

    std::size_t numBytes = first & 0x7F;
    if (numBytes == 0) {
        throw std::runtime_error("Indefinite length is not supported in EMV TLV");
    }

    if (offset + numBytes > buffer.size()) {
        throw std::runtime_error("Unexpected end of buffer in long-form length");
    }

    std::size_t length = 0;
    for (std::size_t i = 0; i < numBytes; ++i) {
        length = (length << 8) | buffer[offset++];
    }

    return length;
}

bool TLVParser::isConstructedTag(const std::string& tag) const {
    if (tag.size() < 2) {
        return false;
    }

    unsigned int firstByte = std::stoul(tag.substr(0, 2), nullptr, 16);
    return (firstByte & 0x20) != 0;
}

std::string TLVParser::bytesToHex(const std::vector<uint8_t>& bytes) const {
    std::ostringstream oss;
    for (uint8_t b : bytes) {
        oss << std::uppercase << std::hex << std::setw(2) << std::setfill('0')
            << static_cast<int>(b);
    }
    return oss.str();
}