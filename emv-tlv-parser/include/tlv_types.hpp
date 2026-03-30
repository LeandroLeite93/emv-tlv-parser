#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

struct TLVNode {
    std::string tag;
    std::size_t length = 0;
    std::vector<uint8_t> value;
    std::string description;
    std::vector<TLVNode> children;
};