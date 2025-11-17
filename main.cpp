/* A.I. Disclaimer: All work for this assignment was completed by myself and entirely without the use
 of artificial intelligence tools such as ChatGPT, MS Copilot, other LLMs, etc. 
 * Author: Steven Gobran
 * Program Description: Concordance Builder using Binary Search Tree
 *   This program creates a concordance for a text file, listing all distinct
 *   words alphabetically with their frequency count and line numbers. It uses
 *   a Binary Search Tree to store word entries (word, frequency, line list).
 *   Words are case-insensitive. The program reads the file line by line,
 *   extracts words, and builds the BST. Final output displays an alphabetized
 *   concordance table showing each word's frequency and line occurrences.
 */

#include <iostream>
#include <fstream>
#include <string>
#include <algorithm>
#include <iomanip>
#include "bst.h"
#include "TextEntry.h"

using namespace std;

// Function prototypes
string toLowerCase(const string& str);
bool isAlpha(char c);
void processLine(const string& line, int lineNum, BinarySearchTree& tree);
void buildConcordance(const string& filename, BinarySearchTree& tree);
void printNode(treeItemType& entry);
void printHeader();

/*
 * Main function
 * Prompts user for filename, builds concordance, and displays results
 */
int main() {
    BinarySearchTree concordanceTree;
    string filename;
    
    // Get filename from user
    cout << "Enter the filename: ";
    cin >> filename;
    
    // Build the concordance from file
    buildConcordance(filename, concordanceTree);
    
    // Check if tree has any words
    if (concordanceTree.SearchTreeIsEmpty()) {
        cout << "No words found in file." << endl;
        return 1;
    }
    
    // Print the concordance in alphabetical order
    printHeader();
    concordanceTree.InorderTraverse(printNode);
    
    return 0;
}

/*
 * Convert string to lowercase
 * Parameters: str - string to convert
 * Returns: lowercase version of string
 */
string toLowerCase(const string& str) {
    string result = str;
    transform(result.begin(), result.end(), result.begin(), ::tolower);
    return result;
}

/*
 * Check if character is alphabetic
 * Parameters: c - character to check
 * Returns: true if alphabetic, false otherwise
 */
bool isAlpha(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

/*
 * Process a single line of text, extract words, and update tree
 * Parameters: line - text line to process
 *             lineNum - current line number
 *             tree - BST to store word entries
 */
void processLine(const string& line, int lineNum, BinarySearchTree& tree) {
    string word = "";
    
    // Extract words character by character
    for (size_t i = 0; i < line.length(); i++) {
        char c = line[i];
        
        if (isAlpha(c)) {
            // Build word
            word += c;
        }
        else {
            // Non-alphabetic character found, process accumulated word
            if (!word.empty()) {
                string lowerWord = toLowerCase(word);
                
                // Try to retrieve existing word from tree
                TextEntry retrievedEntry;
                bool success = false;
                tree.SearchTreeRetrieve(lowerWord, retrievedEntry, success);
                
                if (success) {
                    // Word exists, update its entry
                    retrievedEntry.updateEntry(lineNum);
                    
                    // Delete old entry and insert updated one
                    tree.SearchTreeDelete(lowerWord, success);
                    tree.SearchTreeInsert(retrievedEntry, success);
                }
                else {
                    // New word, create entry and insert
                    TextEntry newEntry(lowerWord, lineNum);
                    tree.SearchTreeInsert(newEntry, success);
                }
                
                word = "";
            }
        }
    }
    
    // Process last word if line doesn't end with punctuation
    if (!word.empty()) {
        string lowerWord = toLowerCase(word);
        
        TextEntry retrievedEntry;
        bool success = false;
        tree.SearchTreeRetrieve(lowerWord, retrievedEntry, success);
        
        if (success) {
            retrievedEntry.updateEntry(lineNum);
            tree.SearchTreeDelete(lowerWord, success);
            tree.SearchTreeInsert(retrievedEntry, success);
        }
        else {
            TextEntry newEntry(lowerWord, lineNum);
            tree.SearchTreeInsert(newEntry, success);
        }
    }
}


 // Build concordance by reading file and processing each line
void buildConcordance(const string& filename, BinarySearchTree& tree) {
    ifstream inputFile(filename);
    
    // Check if file opened successfully
    if (!inputFile) {
        cout << "Error: Cannot open file " << filename << endl;
        return;
    }
    
    string line;
    int lineNum = 1;
    
    // Read file line by line
    while (getline(inputFile, line)) {
        if (!line.empty()) {
            processLine(line, lineNum, tree);
        }
        lineNum++;
    }
    
    inputFile.close();
}

/*
 * Print a single node entry (visit function for tree traversal)
 * Parameters: entry - TextEntry to print
 */
void printNode(treeItemType& entry) {
    cout << entry << endl;
}

/*
 * Print concordance table header
 */
void printHeader() {
    cout << "\nConcordance:\n";
    cout << string(70, '-') << endl;
    cout << left << setw(15) << "Word" 
         << setw(12) << "Frequency" 
         << "Occurs on lines:" << endl;
    cout << string(70, '-') << endl;
}