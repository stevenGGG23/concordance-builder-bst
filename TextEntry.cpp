#include "TextEntry.h"

// Constructor
TextEntry::TextEntry(const string& w, int line) 
    : word(w), frequency(1), lastLine(line) {
    lineNumbers.push_back(line);
}

// Key function for BST
string TextEntry::Key() const {
    return word;
}

// Accessor methods
string TextEntry::getWord() const {
    return word;
}

int TextEntry::getFrequency() const {
    return frequency;
}

list<int> TextEntry::getLineNumbers() const {
    return lineNumbers;
}

int TextEntry::getLastLine() const {
    return lastLine;
}

// Update entry when word appears again
void TextEntry::updateEntry(int lineNum) {
    frequency++;
    // Only add line number if it's different from last recorded line
    if (lineNum != lastLine) {
        lineNumbers.push_back(lineNum);
        lastLine = lineNum;
    }
}

// Overloaded output operator
ostream& operator<<(ostream& out, const TextEntry& entry) {
    out << left << setw(15) << entry.word 
        << setw(12) << entry.frequency;
    
    bool first = true;
    for (int line : entry.lineNumbers) {
        if (!first) out << ", ";
        out << line;
        first = false;
    }
    return out;
}