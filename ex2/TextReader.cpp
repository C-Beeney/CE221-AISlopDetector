// CE221 Assignment 1 (2026/27): Exercise 2 partial implementation, NOT a solution.
// Replace the TODO comments with your own code and comments.
#include "TextReader.h"
#include <iostream>
#include <stdexcept>

TextReader::TextReader(const char* filename) : datasetFilename(filename) {
    datasetFile.open(filename);
    if (!datasetFile) {
        throw std::runtime_error("Cannot open shared text dataset file: " + datasetFilename);
    }
    // First physical line is kept as one-line lookahead.
    if (std::getline(datasetFile, nextLine)) {
        if (!nextLine.empty() && nextLine.back() == '\r') nextLine.pop_back();
        eofFound = false;
    }
}

void TextReader::close() {
    if (datasetFile.is_open()) datasetFile.close();
}

bool TextReader::isNextText() const {
    return !eofFound;
}

std::string TextReader::extractText(const std::string& line) {
    // TODO: find first '|', verify record is valid, return remainder of line.
    // The passage itself may contain additional '|' characters.
    (void)line;
    return "";
}

std::string TextReader::getNextText() {
    if (eofFound) return "";
    std::string line = nextLine;
    ++totalLines; // Includes empty/malformed physical lines for the denominator.
    if (!std::getline(datasetFile, nextLine)) {
        nextLine.clear();
        eofFound = true;
    } else if (!nextLine.empty() && nextLine.back() == '\r') {
        nextLine.pop_back();
    }
    return extractText(line);
}

void TextReader::addExpression(const std::string& expression) {
    // TODO: validate and add at most 3 distinct non-empty expressions.
    // Check expressionCount before using the next array position.
    // Store the new expression at expressions[expressionCount], set the
    // corresponding counts[expressionCount] to 0, then increment expressionCount.
    (void)expression;
}

void TextReader::countMatches(const std::string& passage) {
    // TODO: convert passage and expressions to lowercase and use
    // std::string::find for case-insensitive SUBSTRING matching.
    // No word boundaries, tokenisation, or regular expressions needed.
    // Count at most once per expression for this sample.
    // Update counts[i] for the expression stored in expressions[i].
    (void)passage;
}

void TextReader::setMaxBarWidth(int width) {
    // TODO: reject or handle a width of zero sensibly; default is 10.
    (void)width;
}

void TextReader::printChart(std::ostream& output) const {
    // TODO: sort by count descending (alphabetical ties), output ASCII bars.
    // Use only the first expressionCount positions in the fixed-size arrays.
    // For example, make an int order[3] array containing 0, 1, 2 and
    // sort those indices; then expressions[order[i]] and counts[order[i]]
    // will still refer to the same item. You can also swap both values
    // together when sorting. Do not sort only one of the arrays.
    // Percent denominator is totalLines, including invalid input records.
    // Handle zero lines and all-zero counts. Use maxBarWidth.
    (void)output;
}

std::ostream& operator<<(std::ostream& output, const TextReader& reader) {
    // TODO: print text dataset filename and total line count, then call printChart.
    (void)reader;
    return output;
}
