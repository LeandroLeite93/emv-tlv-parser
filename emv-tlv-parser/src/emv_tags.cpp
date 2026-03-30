#include "emv_tags.hpp"
#include <unordered_map>

std::string getEmvTagDescription(const std::string& tag) {
    static const std::unordered_map<std::string, std::string> emvTags = {
        {"82",   "Application Interchange Profile"},
        {"84",   "Dedicated File (DF) Name"},
        {"95",   "Terminal Verification Results"},
        {"9A",   "Transaction Date"},
        {"9C",   "Transaction Type"},
        {"5F2A", "Transaction Currency Code"},
        {"9F02", "Amount, Authorised"},
        {"9F10", "Issuer Application Data"},
        {"9F26", "Application Cryptogram"},
        {"9F36", "Application Transaction Counter"},
        {"9F37", "Unpredictable Number"},
        {"70",   "EMV Record Template"},
        {"77",   "Response Message Template Format 2"},
        {"6F",   "FCI Template"},
        {"A5",   "FCI Proprietary Template"}
    };

    auto it = emvTags.find(tag);
    return (it != emvTags.end()) ? it->second : "Unknown tag";
}