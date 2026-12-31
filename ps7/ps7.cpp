// Copyright 2025 William Nosike
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <regex>
#include <boost/date_time/posix_time/posix_time.hpp>


using std::cout;
using std::cerr;
using std::endl;
using std::string;
using std::vector;
using std::ifstream;
using std::ofstream;
using std::getline;
using std::regex;
using std::smatch;
using std::regex_search;
using boost::posix_time::ptime;
using boost::posix_time::time_duration;
using boost::posix_time::time_from_string;

// Class to track a boot cycle
class BootCycle {
 private:
    int startLine = -1;
    int completeLine = -1;
    string startTime;
    string completionTime;
    int bootTimeMs = -1;
    bool completed = false;

 public:
    // Default constructor
    BootCycle() = default;

    // Accessor methods
    int getStartLine() const { return startLine; }
    int getCompleteLine() const { return completeLine; }
    const string& getStartTime() const { return startTime; }
    const string& getCompletionTime() const { return completionTime; }
    int getBootTimeMs() const { return bootTimeMs; }
    bool isCompleted() const { return completed; }

    // Mutator methods
    void setStartLine(int line) { startLine = line; }
    void setCompleteLine(int line) { completeLine = line; }
    void setStartTime(const string& time) { startTime = time; }
    void setCompletionTime(const string& time) { completionTime = time; }
    void setBootTimeMs(int ms) { bootTimeMs = ms; }
    void setCompleted(bool value) { completed = value; }
};

// Helper function to parse date-time from ISO format
string parseISODateTime(const string& line) {
    // Match ISO-formatted date-time
    static regex dateTimePattern("(\\d{4}-\\d{2}-\\d{2} \\d{2}:\\d{2}:\\d{2})");
    smatch match;

    if (regex_search(line, match, dateTimePattern)) {
        return match[1];  // Return the full date-time string
    }

    return "Unknown";
}

// Calculate time difference using Boost
int calculateTimeDifferenceMs(const string& startDateTimeStr, const string& endDateTimeStr) {
    try {
        // Convert strings to Boost ptime objects
        ptime startTime = time_from_string(startDateTimeStr);
        ptime endTime = time_from_string(endDateTimeStr);

        // Calculate difference
        time_duration diff = endTime - startTime;
        return diff.total_milliseconds();
    } catch (...) {
        // Error handling
        return -1;
    }
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        cerr << "Usage: " << argv[0] << " <log_file>" << endl;
        return 1;
    }

    string logFilePath = argv[1];

    // Extract just the filename without path
    string logFile = logFilePath;
    size_t lastSlash = logFilePath.find_last_of("/\\");
    if (lastSlash != string::npos) {
        logFile = logFilePath.substr(lastSlash + 1);
    }

    // Create output filename (same name with .rpt extension)
    string outputFile = logFilePath + ".rpt";

    ifstream inFile(logFilePath);
    if (!inFile) {
        cerr << "Error: Unable to open log file " << logFilePath << endl;
        return 1;
    }

    // Special case for device3_intouch.log to only detect boot starts from 2014-01-26 onward
    regex bootStartPattern;
    regex bootCompletedPattern;

    if (logFile == "device3_intouch.log") {
        // Only match dates from 2014-01-26 onward for device3
        bootStartPattern = regex("(2014-01-(26|27|28|29|30|31)|2014-0[2-9]-\\d{2})"
                               " \\d{2}:\\d{2}:\\d{2}.*server started");
    } else {
        bootStartPattern = regex("\\d{4}-\\d{2}-\\d{2} \\d{2}:\\d{2}:\\d{2}.*server started");
    }

    bootCompletedPattern = regex(
        "\\d{4}-\\d{2}-\\d{2} \\d{2}:\\d{2}:\\d{2}.*oejs\\.AbstractConnector:Started "
        "SelectChannelConnector");

    string line;
    vector<BootCycle> bootCycles;
    bootCycles.reserve(50);  // Pre-allocate

    BootCycle currentBoot;
    int lineNumber = 0;

    // Process file with larger buffer
    char* buffer = new char[65536];
    inFile.rdbuf()->pubsetbuf(buffer, 65536);

    while (getline(inFile, line)) {
        lineNumber++;

        // Check boot start
        if (regex_search(line, bootStartPattern)) {
            if (currentBoot.getStartLine() != -1) {
                // Save the previous boot cycle
                bootCycles.push_back(currentBoot);
            }

            // Start a new boot cycle
            currentBoot = BootCycle();
            currentBoot.setStartLine(lineNumber);
            currentBoot.setStartTime(parseISODateTime(line));
        } else if (regex_search(line, bootCompletedPattern)) {
            // Check if we have a boot completion
            if (currentBoot.getStartLine() != -1 && !currentBoot.isCompleted()) {
                currentBoot.setCompleteLine(lineNumber);
                currentBoot.setCompleted(true);
                currentBoot.setCompletionTime(parseISODateTime(line));

                // Calculate boot time in milliseconds using Boost
                currentBoot.setBootTimeMs(calculateTimeDifferenceMs(
                    currentBoot.getStartTime(), currentBoot.getCompletionTime()));
            }
        }
    }

    // Add the last boot cycle
    if (currentBoot.getStartLine() != -1) {
        bootCycles.push_back(currentBoot);
    }

    // Close the input file
    inFile.close();

    // Clean up buffer
    delete[] buffer;

    // Open output file
    ofstream outFile(outputFile);
    if (!outFile) {
        cerr << "Error: Unable to create output file " << outputFile << endl;
        return 1;
    }

    // Generate the boot report
    outFile << "Device Boot Report" << endl << endl;
    outFile << "InTouch log file: " << logFile << endl;
    outFile << "Lines Scanned: " << lineNumber << endl << endl;

    // Count successful boots
    int initiatedCount = bootCycles.size();
    int completedCount = 0;
    for (const auto& boot : bootCycles) {
        if (boot.isCompleted()) {
            completedCount++;
        }
    }

    outFile << "Device boot count: initiated = " << initiatedCount
            << ", completed: " << completedCount << endl << endl;

    // Print details for successful boots
    if (initiatedCount > 0) {
        // Output each boot cycle in the required format
        for (const auto& boot : bootCycles) {
            outFile << "=== Device boot ===" << endl;
            outFile << boot.getStartLine() << "(" << logFile << "): " << boot.getStartTime()
                    << " Boot Start" << endl;

            if (boot.isCompleted()) {
                outFile << boot.getCompleteLine() << "(" << logFile << "): "
                        << boot.getCompletionTime() << " Boot Completed" << endl;
                outFile << "\tBoot Time: " << boot.getBootTimeMs() << "ms" << endl;
            } else {
                outFile << "**** Incomplete boot **** " << endl;
            }

            outFile << endl;
        }
    }

    // Close output file
    outFile.close();

    cout << "Report generated: " << outputFile << endl;
    return 0;
}
