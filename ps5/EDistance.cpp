// Copyright 2025 <Jordan Charlot>
#include "EDistance.hpp"
#include <algorithm>
#include <sstream>
#include <iomanip>

EDistance::EDistance(const std::string& s1,
    const std::string& s2) : x(s1), y(s2) {
    M = x.length();
    N = y.length();

    // Allocate the matrix
    opt = new int*[M+1];
    for (int i = 0; i <= M; i++) {
        opt[i] = new int[N+1];
    }
}

EDistance::~EDistance() {
    for (int i = 0; i <= M; i++) {
        delete[] opt[i];
    }
    delete[] opt;
}

int EDistance::penalty(char a, char b) {
    return (a == b) ? 0 : 1;
}

int EDistance::min3(int a, int b, int c) {
    return std::min({a, b, c});
}

int EDistance::optDistance() {
    initializeMatrix();
    fillMatrix();
    return opt[0][0];
}

void EDistance::initializeMatrix() {
    // Initialize bottom row
    for (int j = 0; j <= N; j++) {
        opt[M][j] = 2 * (N - j);
    }

    // Initialize right column
    for (int i = 0; i <= M; i++) {
        opt[i][N] = 2 * (M - i);
    }
}

void EDistance::fillMatrix() {
    // Fill the matrix from bottom to top, right to left
    for (int i = M-1; i >= 0; i--) {
        for (int j = N-1; j >= 0; j--) {
            int match = opt[i+1][j+1] + penalty(x[i], y[j]);
            int gapX = opt[i+1][j] + 2;  // gap in x
            int gapY = opt[i][j+1] + 2;  // gap in y
            opt[i][j] = min3(match, gapX, gapY);
        }
    }
}

std::string EDistance::alignment() {
    std::ostringstream oss;
    int i = 0, j = 0;

    while (i < M || j < N) {
        if (i < M && j < N && opt[i][j]
            == opt[i+1][j+1] + penalty(x[i], y[j])) {
            // Match or mismatch
            oss << x[i] << " " << y[j] << " " << penalty(x[i], y[j]) << "\n";
            i++;
            j++;
        } else if (i < M && opt[i][j] == opt[i+1][j] + 2) {
            // Gap in y
            oss << x[i] << " - 2\n";
            i++;
        } else if (j < N && opt[i][j] == opt[i][j+1] + 2) {
            // Gap in x
            oss << "- " << y[j] << " 2\n";
            j++;
        }
    }

    return oss.str();
}
