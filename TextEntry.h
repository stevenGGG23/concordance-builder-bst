#ifndef TEXTENTRY_H
#define TEXTENTRY_H

#include <string>
#include <list>
#include <iostream>
#include <iomanip>

using namespace std;

class TextEntry {
private:
    string word;
    int frequency;
    list<int> lineNumbers;
    int lastLine;

public:
    // Constructor
    TextEntry(const string& w = "", int line = 0);
    
    // Key function - returns the key for BST comparison
    string Key() const;
    
    // Accessor methods
    string getWord() const;
    int getFrequency() const;
    list<int> getLineNumbers() const;
    int getLastLine() const;
    
    // Mutator method to update entry when word is encountered again
    void updateEntry(int lineNum);
    
    // Friend function for output
    friend ostream& operator<<(ostream& out, const TextEntry& entry);
};

#endif