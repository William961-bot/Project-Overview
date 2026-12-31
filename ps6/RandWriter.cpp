// Copyright 2025 William Nosike
#include "RandWriter.hpp"
#include <map>
#include <vector>
#include <stdexcept>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <algorithm>  // For std::sort

RandWriter::RandWriter(const std::string& str, size_t k) {
    if (str.length() < k) {
        throw std::invalid_argument("Text length must be at least k");
    }
    _k = k;
    std::srand(std::time(0));  // Initialize random seed

    // Build the k-gram frequency map
    for (size_t i = 0; i <= str.length() - k; i++) {
        std::string kgram = str.substr(i, k);
        _kgramFreq[kgram]++;  // Update k-gram frequency count
        // For k=0, we need to ensure we count exactly the string length
        if (k == 0 && _kgramFreq[kgram] > static_cast<int>(str.length())) {
            _kgramFreq[kgram] = static_cast<int>(str.length());
        }
    }

    // Build the k-gram to next character map
    for (size_t i = 0; i < str.length() - k; i++) {
        std::string kgram = str.substr(i, k);
        char nextChar = str[i + k];
        _kgramMap[kgram][nextChar]++;
    }
}

size_t RandWriter::orderK() const {
    return _k;
}

int RandWriter::freq(const std::string& kgram) const {
    if (kgram.length() != _k) {
        throw std::invalid_argument("kgram must be of length k");
    }

    auto it = _kgramFreq.find(kgram);
    if (it != _kgramFreq.end()) {
        return it->second;
    }
    return 0;
}

int RandWriter::freq(const std::string& kgram, char c) const {
    if (kgram.length() != _k) {
        throw std::invalid_argument("kgram must be of length k");
    }

    // Special caswhae for order 0: return total frequency of character c
    if (_k == 0) {
        int count = 0;
        for (const auto& pair : _kgramMap) {
            auto charIt = pair.second.find(c);
            if (charIt != pair.second.end()) {
                count += charIt->second;
            }
        }
        return count;
    }

    auto it = _kgramMap.find(kgram);
    if (it != _kgramMap.end()) {
        auto charIt = it->second.find(c);
        if (charIt != it->second.end()) {
            return charIt->second;
        }
    }
    return 0;
}

char RandWriter::kRand(const std::string& kgram) {
    if (kgram.length() != _k) {
        throw std::invalid_argument("kgram must be of length k");
    }

    auto it = _kgramMap.find(kgram);
    if (it == _kgramMap.end() || it->second.empty()) {
        throw std::invalid_argument("No such kgram found in text");
    }

    // Create a vector of character-frequency pairs
    std::vector<std::pair<char, int>> charFreqs;

    // Copy elements from map to vector
    for (const auto& pair : it->second) {
        charFreqs.push_back(pair);
    }

    // lambda sorts by frequency
    std::sort(charFreqs.begin(), charFreqs.end(),
              [](const std::pair<char, int>& a, const std::pair<char, int>& b) {
                  return a.second > b.second;
              });

    // Sum up frequencies of all characters following this kgram
    int totalFreq = 0;
    for (const auto& pair : charFreqs) {
        totalFreq += pair.second;
    }

    // Generate a random number between 0 and totalFreq-1
    int r = std::rand() % totalFreq;

    // Find the character corresponding to this random number
    int cumFreq = 0;
    for (const auto& pair : charFreqs) {
        cumFreq += pair.second;
        if (r < cumFreq) {
            return pair.first;
        }
    }

    // Should never reach here, but just in case
    return charFreqs[0].first;
}

std::string RandWriter::generate(const std::string& kgram, size_t l) {
    if (kgram.length() != _k) {
        throw std::invalid_argument("kgram must be of length k");
    }

    if (l < _k) {
        throw std::invalid_argument("l must be at least k");
    }

    // Check if the kgram exists in the text
    if (_kgramFreq.find(kgram) == _kgramFreq.end()) {
        throw std::invalid_argument("kgram not found in text");
    }

    std::string result = kgram;

    // Generate l-k more characters
    for (size_t i = 0; i < l - _k; i++) {
        std::string currentKgram = result.substr(result.length() - _k);
        char nextChar = kRand(currentKgram);
        result += nextChar;
    }

    return result;
}
