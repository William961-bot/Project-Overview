// Copyright 2025 William Nosike
#include <iostream>
#include <sstream>
#include <string>
#include "RandWriter.hpp"

int main(int argc, char* argv[]) {
    // Check command line arguments
    if (argc != 3) {
        std::cerr << "Usage: " << argv[0] << " k L" << std::endl;
        return 1;
    }

    // Parse command line arguments
    int k = std::stoi(argv[1]);
    int L = std::stoi(argv[2]);

    // Validate k and L
    if (k < 0) {
        std::cerr << "Error: k must be non-negative" << std::endl;
        return 1;
    }

    if (L < k) {
        std::cerr << "Error: L must be at least k" << std::endl;
        return 1;
    }

    try {
        // Read text from standard input
        std::stringstream buffer;
        buffer << std::cin.rdbuf();
        std::string text = buffer.str();

        // Ensure the text is long enough
        if (text.length() < static_cast<size_t>(k)) {
            std::cerr << "Error: Input text must have length at least k" << std::endl;
            return 1;
        }

        // Create the Markov model and generate text
        RandWriter model(text, k);
        std::string seed = text.substr(0, k);
        std::string generated = model.generate(seed, L);
        std::cout << generated;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}
