# Concordance Builder using Binary Search Tree

A C++ program that creates a concordance for text files, listing all distinct words alphabetically with their frequency count and line numbers where they appear.

## Author
Steven Gobran

## Description
This program builds a concordance using a Binary Search Tree data structure. It reads a text file, extracts words (case-insensitive), and tracks their frequency and line occurrences. The final output displays an alphabetized table showing each word's frequency and the lines on which it appears.

## Features
- **Binary Search Tree Implementation**: Efficient storage and retrieval of word entries
- **Case-Insensitive Processing**: "Peter" and "peter" are treated as the same word
- **Line Tracking**: Records all line numbers where each word appears
- **Formatted Output**: Displays results in a clean, readable table format

## Files
- `main.cpp` - Main program with concordance building logic
- `TextEntry.h` - Header file for TextEntry class (word entry data)
- `TextEntry.cpp` - Implementation of TextEntry class
- `bst.h` - Binary Search Tree class header
- `bst.cpp` - Binary Search Tree class implementation
- `makefile` - Compilation instructions
- `text1.dat` - Sample input file (Peter Piper)
- `text2.dat` - Sample input file (Computer Science text)

## Compilation
```bash
