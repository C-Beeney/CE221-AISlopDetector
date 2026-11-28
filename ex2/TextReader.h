/**
 * CE221 Assignment 1 (2026/27): Exercise 2 batch scanner starter.
 * Implement the unfinished member functions in TextReader.cpp.
 * You may add helper functions; preserve the public interface below.
 */
#ifndef TEXT_READER_H
#define TEXT_READER_H

#include <fstream>
#include <iosfwd>
#include <string>

class TextReader {
public:
    explicit TextReader(const char* filename);
    void close();

    // One-line lookahead for shared/texts.txt: each call to getNextText() consumes one physical line.
    bool isNextText() const;
    std::string getNextText();

    // Students implement expression storage, matching/counting and chart output.
    void addExpression(const std::string& expression); // at most 3, loaded from shared/slop_dictionary.txt
    void countMatches(const std::string& passage);     // substring search; 1 match/sample/expression
    void setMaxBarWidth(int width);            // default 10
    void printChart(std::ostream& output) const;       // reusable chart function

    // Output filename, physical line count, and a sorted chart; do not print full text.
    friend std::ostream& operator<<(std::ostream& output, const TextReader& reader);

private:
    std::ifstream datasetFile;
    std::string datasetFilename;
    std::string nextLine;
    bool eofFound = true;
    int totalLines = 0;
    int maxBarWidth = 10;
    // Fixed-size arrays: the dictionary contains at most three expressions.
    // Only positions 0 to expressionCount - 1 contain active entries.
    // counts[i] records how many passages matched expressions[i].
    std::string expressions[3];
    int counts[3] = {0, 0, 0};
    int expressionCount = 0;

    // Return everything after the first '|' in a valid line, or "" if invalid.
    static std::string extractText(const std::string& line);
};

#endif
