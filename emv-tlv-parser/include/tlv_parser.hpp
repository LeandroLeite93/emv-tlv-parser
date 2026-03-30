#pragma once

#include "tlv_types.hpp"
#include <string>
#include <vector>

class TLVParser {
public:
    std::vector<TLVNode> parseHex(const std::string& hex);

private:
    std::vector<uint8_t> hexToBytes(const std::string& hex);
    std::vector<TLVNode> parseBuffer(const std::vector<uint8_t>& buffer, std::size_t& offset, std::size_t end);

    std::string parseTag(const std::vector<uint8_t>& buffer, std::size_t& offset);
    std::size_t parseLength(const std::vector<uint8_t>& buffer, std::size_t& offset);
    bool isConstructedTag(const std::string& tag) const;
    std::string bytesToHex(const std::vector<uint8_t>& bytes) const;
};