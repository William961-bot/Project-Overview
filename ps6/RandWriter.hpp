// Copyright 2025 William Nosike
#include <string>
#include <map>

class RandWriter {
 public:
    // Create a Markov model of order k from given text
    RandWriter(const std::string& str, size_t k);

    // Return order k of Markov model
    size_t orderK() const;

    // Number of occurrences of kgram in text
    int freq(const std::string& kgram) const;

    // Number of times that character c follows kgram
    int freq(const std::string& kgram, char c) const;

    // Random character following given kgram
    char kRand(const std::string& kgram);

    // Generate a string of length l characters starting with kgram
    std::string generate(const std::string& kgram, size_t l);

 private:
    // Map from k-grams to frequency counts of all following characters
    std::map<std::string, std::map<char, int>> _kgramMap;

    // Map to keep track of k-gram frequencies
    std::map<std::string, int> _kgramFreq;
    // Order of Markov model
    size_t _k;
};
